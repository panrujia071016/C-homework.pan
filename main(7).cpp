#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// ============ Time 类（沿用第四章）============
class Time {
private:
    int hour;
    int minute;
public:
    // 默认 00:00
    Time() : hour(0), minute(0) {}
    Time(int h, int m) : hour(h), minute(m) {}

    int toMinutes() const { return hour * 60 + minute; }

    string toString() const {
        char buf[8];
        snprintf(buf, sizeof(buf), "%02d:%02d", hour, minute);
        return string(buf);
    }
};

// ============ 座位类型 ============
enum SeatType { Standard, Quiet };

string seatName(SeatType t) { return t == Standard ? "标准座" : "安静座"; }
int seatPrice(SeatType t)   { return t == Standard ? 2 : 3; }

// ============ StudySession 类（沿用第四章 + 第六章新增 name）============
class StudySession {
private:
    int id;
    SeatType seat;
    Time start;
    Time end;
    string name;          // 第六章新增，保留空格
    bool finished;
public:
    // 构造：编号、座位、开始时间、姓名；初始“使用中”，时长/费用为0
    StudySession() : id(0), seat(Standard), start(), end(), name(""), finished(false) {}
    StudySession(int id, SeatType seat, Time start, const string& name)
        : id(id), seat(seat), start(start), end(), name(name), finished(false) {}

    int getId() const { return id; }
    string getName() const { return name; }
    void setName(const string& n) { name = n; }

    // 首次合法结束返回 true 并结算；重复结算或结束不晚于开始返回 false，状态不变
    bool finish(Time e) {
        if (finished) return false;
        if (e.toMinutes() <= start.toMinutes()) return false;
        end = e;
        finished = true;
        return true;
    }

    bool isFinished() const { return finished; }

    int durationMinutes() const {
        if (!finished) return 0;
        return end.toMinutes() - start.toMinutes();
    }

    // 不足30分钟按一段计费；未结束为0
    int feeYuan() const {
        if (!finished) return 0;
        int dur = durationMinutes();
        int segs = (int)ceil(dur / 30.0);
        return segs * seatPrice(seat);
    }

    void show() const {
        cout << "编号 " << id << " | 姓名: " << name
             << " | " << seatName(seat)
             << " | 开始 " << start.toString();
        if (finished) {
            cout << " - 结束 " << end.toString()
                 << " | " << durationMinutes() << "分钟 / "
                 << feeYuan() << "元 | 已结束";
        } else {
            cout << " | 使用中 / 0元";
        }
        cout << endl;
    }
};

// ============ 04 三个数组函数 ============
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; ++i)
        if (a[i].getId() == id) return &a[i];
    return nullptr;
}

int countFinished(const StudySession* a, int n) {
    int c = 0;
    for (int i = 0; i < n; ++i)
        if (a[i].isFinished()) ++c;
    return c;
}

int totalFee(const StudySession* a, int n) {
    int s = 0;
    for (int i = 0; i < n; ++i)
        s += a[i].feeYuan();
    return s;
}

int main() {
    cout << "================= 05 规定演示 =================" << endl;
    StudySession records[3] = {
        StudySession(101, Standard, Time(8, 10),  "张同学"),
        StudySession(202, Quiet,    Time(9, 0),   "李同学"),
        StudySession(303, Standard, Time(10, 0),  "Chen Ming")
    };
    int n = 3;
    // 通过指针结算 101、202
    StudySession* p1 = findById(records, n, 101);
    if (p1) p1->finish(Time(9, 5));
    StudySession* p2 = findById(records, n, 202);
    if (p2) p2->finish(Time(10, 31));

    for (int i = 0; i < n; ++i) records[i].show();
    cout << "汇总：已结束 " << countFinished(records, n)
         << " 条，使用中 " << (n - countFinished(records, n))
         << " 条，总费用 " << totalFee(records, n) << " 元" << endl;
    cout << "（预期：已结束2条，使用中1条，总费用16元）" << endl << endl;

    cout << "================= 06 必做测试 =================" << endl;

    // 测试1 默认Time；Time(8,10)
    Time t0; Time t810(8, 10);
    cout << "测试1  默认 " << t0.toString() << "/" << t0.toMinutes()
         << "分；8:10 " << t810.toString() << "/" << t810.toMinutes()
         << "分  [预期 00:00/0；08:10/490]" << endl;

    // 测试2 新记录尚未结束
    StudySession rec(900, Standard, Time(8, 0), "测试");
    cout << "测试2  isFinished=" << (rec.isFinished()?"true":"false")
         << " 时长=" << rec.durationMinutes() << " 费用=" << rec.feeYuan()
         << "  [预期 false/0/0]" << endl;

    // 测试3 标准座55分钟；安静座91分钟
    StudySession s3a(1, Standard, Time(8,0), "A"), s3b(2, Quiet, Time(8,0), "B");
    s3a.finish(Time(8,55)); s3b.finish(Time(9,31));
    cout << "测试3  标准55分=" << s3a.feeYuan() << "元；安静91分="
         << s3b.feeYuan() << "元  [预期 4；12]" << endl;

    // 测试4 标准座30分钟；31分钟
    StudySession s4a(1, Standard, Time(8,0), "A"), s4b(2, Standard, Time(8,0), "B");
    s4a.finish(Time(8,30)); s4b.finish(Time(8,31));
    cout << "测试4  标准30分=" << s4a.feeYuan() << "元；31分="
         << s4b.feeYuan() << "元  [预期 2；4]" << endl;

    // 测试5 结束等于/早于开始；再合法
    StudySession s5(1, Standard, Time(8,0), "A");
    bool f1 = s5.finish(Time(8,0));   // 等于 -> false
    bool f2 = s5.finish(Time(7,59));  // 早于 -> false
    bool f3 = s5.finish(Time(8,30));  // 合法 -> true
    cout << "测试5  等于=" << f1 << " 早于=" << f2 << " 合法=" << f3
         << "  [预期 0;0;1]" << endl;

    // 测试6 再次结束已完成
    int feeBefore = s5.feeYuan();
    bool f6 = s5.finish(Time(9,0));
    cout << "测试6  重复结束=" << (f6?"true":"false") << " 费用不变="
         << s5.feeYuan() << "(原" << feeBefore << ")  [预期 false; 费用保持不变]" << endl;

    // 测试7 查找首/末/缺失
    StudySession* pf = findById(records, n, 101);
    StudySession* pl = findById(records, n, 303);
    StudySession* pn = findById(records, n, 999);
    cout << "测试7  101->" << (pf?to_string(pf->getId()):"null")
         << " 303->" << (pl?to_string(pl->getId()):"null")
         << " 999->" << (pn?to_string(pn->getId()):"nullptr")
         << "  [预期 101;303;nullptr]" << endl;

    // 测试8 通过101指针结算，records[0]已结束其余不变（演示中已结算，这里用独立数组再验）
    StudySession arr8[2] = { StudySession(101, Standard, Time(8,0), "X"),
                             StudySession(202, Quiet, Time(9,0), "Y") };
    StudySession* p8 = findById(arr8, 2, 101);
    if (p8) p8->finish(Time(8,40));
    cout << "测试8  records[0]已结束=" << (arr8[0].isFinished()?"是":"否")
         << " 其余records[1]已结束=" << (arr8[1].isFinished()?"是":"否")
         << "  [预期 是;否]" << endl;

    // 测试9 汇总；n为0
    cout << "测试9  已结束=" << countFinished(records, n)
         << " 总费用=" << totalFee(records, n)
         << "；n=0 已结束=" << countFinished(records, 0)
         << " 总费用=" << totalFee(records, 0)
         << "  [预期 2;16;0;0]" << endl;

    // 测试10 复制未结束的101为backup，原55分，backup30分
    StudySession rec10(101, Standard, Time(8,0), "张同学");
    StudySession backup = rec10;           // 复制构造（独立对象）
    rec10.finish(Time(8,55));              // 原记录 55分钟 -> 4元
    // backup 仍是未结束，给它单独结束30分钟 -> 2元
    backup.finish(Time(8,30));             // 30分钟 -> 2元
    cout << "测试10 原记录=" << rec10.feeYuan() << "元; backup="
         << backup.feeYuan() << "元  [预期 4;2] backup为独立对象不加入原数组" << endl;

    // 测试11 姓名含空格保留
    StudySession s11(1, Standard, Time(8,0), "");
    s11.setName("Chen Ming");
    cout << "测试11 姓名=[" << s11.getName() << "] 空格保留="
         << (s11.getName()=="Chen Ming"?"是":"否")
         << "  [预期 Chen Ming 空格保留]" << endl;

    return 0;
}
