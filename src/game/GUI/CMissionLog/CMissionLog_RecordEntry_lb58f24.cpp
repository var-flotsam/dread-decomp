// GUI::CMissionLog (unit 1706): records a mission log entry. With a target it hands the target the
// entry's ids; otherwise a new entry is shown and stored, a new goal (kind 2) is appended to the log's
// text. Names and layouts are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "base/math/CVector.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkGuiEvent.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkIngameMenuMsg.h"
#include "game/UnkMissionLog.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;

char* fn_7100067204(char* p0, char* p1);
bool CMissionLog_StoreEntryListsInBlackboards(UnkMissionLog* self, bool flag);
struct UnkObject_lb30fa0;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71727650a8;

using UnkMissionLogRecords_lb58f24 = UnkElemArray<UnkMsg_lb30fa0>;

// The target's list of ids, which fn_71000ce19c copies another one into.
struct UnkTargetIds_lb58f24 {
    u8 unk_0x0[0x28];

    UnkTargetIds_lb58f24& operator=(const UnkIdList_lb30fa0& other) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(this), reinterpret_cast<const UnkStruct_0x28*>(&other));
        return *this;
    }
};

struct UnkMissionLogTarget_lb58f24 {
    u8 pad_0x0[0x10];
    UnkTargetIds_lb58f24 ids;  // 0x10
};

struct UnkMissionLogLabel_lb58f24 {
    u8 pad_0x0[0x218];
    UnkGuiText shown_text;  // 0x218
};

// A text built for the label (fn_7100066b38 builds it, fn_7100066e44 destroys it).
struct UnkLogText_lb58f24 : UnkGuiText {
    explicit UnkLogText_lb58f24(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    explicit UnkLogText_lb58f24(const UnkGuiText& other) { fn_7100066cac(this, &other); }
    ~UnkLogText_lb58f24() { fn_7100066e44(this); }
    void Append(UnkLogText_lb58f24&& other) {
        fn_7100067204(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&other));
    }
};

struct UnkMissionLog_lb58f24 {
    u8 pad_0x0[0x230];
    UnkMissionLogTarget_lb58f24* target;  // 0x230
    u8 pad_0x238[0x8];
    UnkMissionLogLabel_lb58f24* label;      // 0x240
    UnkMissionLogRecords_lb58f24 entries;   // 0x248
    UnkMissionLogRecords_lb58f24 goals;     // 0x270
    u8 pad_0x298[0xc];
    bool field_0x2a4;

    // Whether an entry or a goal has this id, looked for from the last.
    bool HasEntry(const base::UnkPooledStrId<g_string_pool>& id) const {
        const UnkMsg_lb30fa0* data = entries.data;
        u64 n = entries.count;
        if (n == 0)
            return false;
        do {
            if (data[n - 1].id == id)
                return true;
        } while (--n != 0);
        return false;
    }
    bool HasGoal(const base::UnkPooledStrId<g_string_pool>& id) const {
        if (goals.count == 0)
            return false;
        u64 n = goals.count;
        do {
            if (goals.data[n - 1].id == id)
                return true;
        } while (--n != 0);
        return false;
    }
};

struct UnkMissionLogRequest {
    s32 kind;
    CStrId id;
};

struct UnkMissionLogList {
    u8 pad_0x0[0x1c8];
    s32 count;  // 0x1c8
};

struct UnkMissionLogEntry_b59574 {
    u8 pad_0x0[0x8c];
    f32 width;   // 0x8c
    f32 height;  // 0x90
};

struct UnkMissionLogSelf {
    u8 pad_0x0[0x238];
    UnkMissionLogList* list;  // 0x238
};

UnkMissionLogEntry_b59574* fn_71011c08e4(UnkMissionLogList* list, CStrId* id, s32 mode, bool flag);

// CLEANUP(steering): union: holds the request's id, which is built and released by hand
void fn_7100b59574(UnkMissionLogSelf* self, UnkMissionLogRequest* request, bool flag) {
    if (request->kind == 2)
        return;
    UnkMissionLogList* list = self->list;
    s32 count = list->count;
    union IdStorage {
        CStrId id;
        IdStorage() {}
        ~IdStorage() {}
    } storage;
    new (&storage.id) CStrId(request->id);
    UnkMissionLogEntry_b59574* entry = fn_71011c08e4(list, &storage.id, 2, flag);
    storage.id.~CStrId();
    UnkGuiEvent event;
    s32 next = count + 1;
    {
        s32 kind = 0x2b;
        fn_710120235c(&event, reinterpret_cast<UnkGuiDisplayObject*>(self), &kind, nullptr);
    }
    (*reinterpret_cast<void (***)(UnkMissionLogEntry_b59574*, UnkGuiEvent*)>(entry))[0xd8 / 8](entry, &event);
    base::math::CVector2D size;
    f32 height = entry->height;
    UnkGuiDisplayObject* object = reinterpret_cast<UnkGuiDisplayObject*>(self->list);
    height *= static_cast<f32>(next);
    size.x = entry->width;
    size.y = height;
    fn_71011cf8d0(object, &size);
    fn_7101202488(&event);
}

// Shows a new entry from its own copy of the record.
inline void ShowEntry(UnkMissionLog_lb58f24* self, UnkMsg_lb30fa0 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(self), reinterpret_cast<UnkMissionLogRequest*>(&record), true);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b58f24(UnkObject_lb30fa0* log, UnkMsg_lb30fa0 msg) {
    UnkMissionLog_lb58f24* self = reinterpret_cast<UnkMissionLog_lb58f24*>(log);
    if (self->target) {
        self->target->ids = msg.ids;
    } else {
        switch (msg.field_0x0) {
        case 2:
            if (!self->HasGoal(msg.id)) {
                UnkLogText_lb58f24 text(reinterpret_cast<const CStrId&>(msg.id).Text());
                text.Append(UnkLogText_lb58f24("+"));
                UnkMissionLogRecords_lb58f24& goals = self->goals;
                if (goals.count != 0) {
                    text.Append(UnkLogText_lb58f24("\n\n"));
                    text.Append(UnkLogText_lb58f24(self->label->shown_text));
                }
                fn_71011ec468(reinterpret_cast<UnkGuiLabel*>(self->label), text, false);
                fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&goals), reinterpret_cast<const UnkElem38*>(&msg));
            }
            break;
        case 0:
            if (self->HasEntry(msg.id))
                break;
            // fallthrough
        default:
            ShowEntry(self, msg);
            fn_7100b593d0(reinterpret_cast<UnkElem38Array*>(&self->entries), reinterpret_cast<const UnkElem38*>(&msg));
            break;
        }
    }
    if (!self->field_0x2a4) {
        self->field_0x2a4 = reinterpret_cast<const CStrId&>(msg.id) == g_unk_71727650a8;
        CMissionLog_StoreEntryListsInBlackboards(reinterpret_cast<UnkMissionLog*>(self), false);
    }
}
