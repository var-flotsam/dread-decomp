// GUI::CMissionLog (unit 1706): records a mission log entry. With a target it hands the target the
// entry's ids; otherwise a new entry is shown and stored, a new goal (kind 2) is appended to the log's
// text. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/UnkWideStr_0x20.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkIngameMenuMsg.h"
#include "game/UnkMissionLog.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;

char* fn_7100067204(char* p0, char* p1);
bool CMissionLog_StoreEntryListsInBlackboards(UnkMissionLog* self, bool flag);
struct UnkMissionLogSelf;
struct UnkMissionLogRequest;
void fn_7100b59574(UnkMissionLogSelf* self, UnkMissionLogRequest* request, bool flag);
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

    bool HasEntry(const base::UnkPooledStrId<g_string_pool>& id) const {
        if (entries.count == 0)
            return false;
        u64 n = entries.count;
        do {
            if (entries.data[n - 1].id == id)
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

// Shows a new entry (fn_7100b59574 takes its own copy of the record).
inline void ShowEntry(UnkMissionLog_lb58f24* self, UnkMsg_lb30fa0 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(self), reinterpret_cast<UnkMissionLogRequest*>(&record), true);
}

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
                fn_71011ec468(reinterpret_cast<UnkGuiDisplayObject*>(self->label), text, false);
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
