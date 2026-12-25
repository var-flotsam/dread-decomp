// Unit 2615 (the dialogs with ADAM, src/game/UnkAdamDialog.cpp): starts a dialog from a list of page ids. The
// first page opens at once (its speaker is set and, for one of ADAM's, its text goes to the mission log) and the
// others are queued.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiFocusUser318.h"
#include "game/UnkMissionLogTarget_ovb0079.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkDlgId_ovb0069;
struct UnkMissionLogFind_ovb0079;
struct UnkMissionLog_b2de48;
struct UnkStateOwner;

void fn_7100b01c08(void* self, const UnkDlgId_ovb0069* text);
void fn_7100b021fc(UnkGuiFocusUser318* self);
void fn_7100b59b58(UnkMissionLogFind_ovb0079* self, const CStrId* id);
void fn_7100b5cbf0(UnkElem38* self);  // the record's constructor
UnkMissionLog_b2de48* CIngameMenu_GetOrCreateMissionMenu(UnkStateOwner* self);

struct UnkAp_la6faf0;

struct UnkApCallback_la6faf0 {
    UnkAp_la6faf0* object;
    void (*function)(UnkAp_la6faf0*);
    UnkApCallback_la6faf0(UnkAp_la6faf0* o, void (*f)(UnkAp_la6faf0*)) : object(o), function(f) {}
    UnkApCallback_la6faf0(const UnkApCallback_la6faf0& other) : object(other.object), function(other.function) {}
};

struct UnkWordPair_fb89b4 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkAdamDialog;
bool fn_7100fb85cc(UnkAdamDialog* self, f32 volume, f32 fade, const CStrId& key, void* arg2, const char* voice,
                   bool stop, bool lower, const char* text, const UnkWordPair_fb89b4& pair);

struct UnkDialog_lfb7a1c {
    CStrId key;                      // 0x0
    base::snd::SoundHandle voice;    // 0x8
    UnkApCallback_la6faf0 on_close;  // 0x18
    CRntString text;                 // 0x28
    f32 timer;                       // 0x58
    f32 interval;                    // 0x5c
    CRntVector<base::UnkStrIdMember> queue;  // 0x60

    void SetOnClose(UnkApCallback_la6faf0 callback) { on_close = callback; }
};
static_assert(__builtin_offsetof(UnkDialog_lfb7a1c, queue) == 0x60, "layout");

struct UnkDialogHolder_lfb7a1c {
    u8 pad_0x0[0x10];
    UnkMissionLogTarget_ovb0079* target;
};

// The game manager's message callbacks and dialog target.
struct UnkDialogManager_lfb7a1c {
    u8 pad_0x0[0x2128];
    u8 callbacks[0x138];              // 0x2128
    UnkDialogHolder_lfb7a1c* holder;  // 0x2260
};

// A message of the mission log (UnkMlogMessage_b42a1); kind 1 collects the texts of a dialog.
struct UnkMissionLogEntry_lfb7a1c {
    u32 kind;
    CStrId text;
    CRntVector<base::UnkStrIdMember> args;  // 0x10
};
static_assert(sizeof(UnkMissionLogEntry_lfb7a1c) == 0x38, "layout");

// The same, built by its out-of-line constructor.
struct UnkMissionLogMessage_lfb7a1c {
    alignas(8) u8 storage[sizeof(UnkMissionLogEntry_lfb7a1c)];

    UnkMissionLogMessage_lfb7a1c() { fn_7100b5cbf0(reinterpret_cast<UnkElem38*>(this)); }
    ~UnkMissionLogMessage_lfb7a1c() {
        Entry().args.Free();
        Entry().text.~CStrId();
    }

    UnkMissionLogEntry_lfb7a1c& Entry() { return reinterpret_cast<UnkMissionLogEntry_lfb7a1c&>(storage); }
};

static inline UnkDialogManager_lfb7a1c* DialogManager() {
    return reinterpret_cast<UnkDialogManager_lfb7a1c*>(g_unk_7101d47310);
}

static inline UnkMissionLogTarget_ovb0079* DialogTarget() {
    UnkDialogHolder_lfb7a1c* holder = DialogManager()->holder;
    return holder ? holder->target : nullptr;
}

static inline UnkMissionLogFind_ovb0079* MissionLog() {
    return reinterpret_cast<UnkMissionLogFind_ovb0079*>(CIngameMenu_GetOrCreateMissionMenu(
        reinterpret_cast<UnkStateOwner*>(fn_7100deac84(g_unk_7101d47310))));
}

// The id of the scenario the game is in.
static inline CStrId CurrentScenario() {
    UnkGameManager* manager = g_unk_7101d47310;
    return fn_7100dfbda4(manager, *fn_7100de9bf8(manager));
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

static inline const char* CharsOf(const CRntString& text) { return text.data ? text.data : g_empty_text; }

// The part of `text` from `start` up to `end`.
static inline UnkTunableLine SubString(const UnkTunableLine& text, u32 start, u32 end) {
    u32 length = end - start;
    return UnkTunableLine(text.Data() + start, length);
}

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

// Selects the record `id` of the mission log.
static inline void SelectRecord(UnkMissionLogFind_ovb0079* log, CStrId id) { fn_7100b59b58(log, &id); }

// Plays the page's voice and opens it.
static inline bool OpenPage(UnkDialog_lfb7a1c* self, f32 volume, f32 fade, const CStrId& key, CStrId* event, bool stop,
                            bool lower, const char* text, UnkApCallback_la6faf0 on_close) {
    return fn_7100fb85cc(reinterpret_cast<UnkAdamDialog*>(self), volume, fade, key, event, g_empty_text, stop, lower,
                         text, reinterpret_cast<const UnkWordPair_fb89b4&>(on_close));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100fb7a1c(f32 volume, f32 fade, void* manager, const CRntVector<CStrId>* names, bool stop, bool lower,
                   void* text, UnkApCallback_la6faf0 callback) {
    UnkDialog_lfb7a1c* self = static_cast<UnkDialog_lfb7a1c*>(manager);
    fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(&self->queue), reinterpret_cast<const UnkStruct_0x28*>(names));
    CRntString_AssignCString(&self->text, static_cast<const char*>(text));
    self->SetOnClose(callback);
    if (self->queue.count == 0)
        return false;
    CStrId page(reinterpret_cast<const CStrId&>(*fn_71000ce740(&self->queue, 0)));
    PopFront(self->queue);

    if (UnkMissionLogTarget_ovb0079* target = DialogTarget()) {
        fn_7100b021fc(reinterpret_cast<UnkGuiFocusUser318*>(target));
        if (self->queue.count != 0) {
            {
                CStrId event("OnPageClose", true);
                target->field_0x260.ReleaseAndTake(event);
            }
            if (Contains(page, "ADAM"))
                SetSpeaker(target, "#TERM_CHARACTER_ADAM");
            else if (Contains(page, "PROFESSOR"))
                SetSpeaker(target, "#TERM_CHARACTER_PROFESSOR");
        } else {
            CStrId event("OnExit", true);
            target->field_0x260.ReleaseAndTake(event);
        }
    }

    // One of ADAM's texts goes into the mission log, under the area its id names.
    if (Contains(page, "DIAG_ADAM_") && !Contains(page, "_FINAL_")) {
        UnkTunableLine name(StringOf(page));
        u32 start = CStrId("DIAG_ADAM_", true).data->string.length;
        s32 separator = CRntString_FindChar(name.Str(), '_', start);
        u32 end = separator == -1 ? name.Length() : separator;
        CRntString area(static_cast<CRntString&&>(*SubString(name, start, end).Str()));
        if (Contains(page, "DIAG_ADAM_AQUA_3")) {
            CStrId scenario = CurrentScenario();
            if (scenario.data == g_unk_71727c7fe8.data)
                CRntString_AssignCString(&area, "CAVE");
            else if (scenario.data == g_unk_71727c7ff0.data)
                CRntString_AssignCString(&area, "MAGMA");
            else if (scenario.data == g_unk_71727c7ff8.data)
                CRntString_AssignCString(&area, "LAB");
            else if (scenario.data == g_unk_71727c8000.data)
                CRntString_AssignCString(&area, "AQUA");
            else if (scenario.data == g_unk_71727c8008.data)
                CRntString_AssignCString(&area, "FOREST");
            else if (scenario.data == g_unk_71727c8018.data)
                CRntString_AssignCString(&area, "SANC");
            else if (scenario.data == g_unk_71727c8020.data)
                CRntString_AssignCString(&area, "SHIP");
        }
        UnkMissionLogMessage_lfb7a1c message;
        UnkMissionLogEntry_lfb7a1c& entry = message.Entry();
        entry.kind = 1;
        CRntString title("#MLOG_ADAM_");
        CRntString_Append(&title, &area);
        entry.text.ReleaseAndTake(CStrId(CharsOf(title), true));
        CRntString line("#");
        CRntString_AppendCString(&line, page.Text());
        {
            CStrId id(CharsOf(line), true);
            entry.args.EmplaceBack(static_cast<base::UnkStrIdMember&&>(reinterpret_cast<base::UnkStrIdMember&>(id)));
        }
        fn_7100456b7c(DialogManager()->callbacks, reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
        SelectRecord(MissionLog(), entry.text);
    }

    self->key = page;
    bool started;
    {
        CStrId event("OnEnter", true);
        started = OpenPage(self, volume, fade, page, &event, stop, lower,
                           static_cast<const char*>(text), callback);
    }
    if (!started) {
        self->on_close.function(self->on_close.object);
        self->SetOnClose(UnkApCallback_la6faf0(nullptr, nullptr));
    }
    return false;
}
