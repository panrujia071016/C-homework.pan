#include <iostream>
#include <memory>
using namespace std;

// 第六章拓展 · 方向C：动态内存
// 演示 new[] 建费用数组；比较“复制地址”与“逐项复制内容”；
// delete[] 各自释放；unique_ptr 自动释放一个费用对象。
int main() {
    const int n = 3;

    // 用 new[] 在堆上创建费用数组
    int* fees = new int[n];
    for (int i = 0; i < n; ++i) fees[i] = (i + 1) * 2;   // 2 4 6
    cout << "原始 fees: ";
    for (int i = 0; i < n; ++i) cout << fees[i] << " ";
    cout << endl;

    // —— 复制地址：alias 与 fees 指向同一块内存 ——
    int* alias = fees;
    alias[0] = 100;                       // 通过 alias 改，fees 也跟着变
    cout << "复制地址后 fees[0]=" << fees[0]
         << "（alias 与 fees 指向同一块，改 alias 影响 fees）" << endl;

    // —— 逐项复制内容：copy 是独立数组 ——
    int* copy = new int[n];
    for (int i = 0; i < n; ++i) copy[i] = fees[i];
    copy[0] = 50;                         // 改 copy 不影响 fees
    cout << "逐项复制后 copy[0]=" << copy[0]
         << "  fees[0]=" << fees[0]
         << "（独立数组，改 copy 不影响 fees）" << endl;

    // 释放各自申请的数组（alias 不是新申请，不能 delete，否则会重复释放）
    delete[] copy;
    delete[] fees;                        // fees 与 alias 指向同一块，只能释放一次
    cout << "delete[] 已各自释放 fees 与 copy（alias 仅别名不单独释放）" << endl;

    // —— unique_ptr 自动释放单个费用对象 ——
    {
        unique_ptr<int> fee = make_unique<int>(12);
        cout << "unique_ptr 管理的费用=" << *fee
             << "，离开作用域自动释放，无需手动 delete" << endl;
    }
    cout << "（unique_ptr 对象已离开作用域并自动释放）" << endl;
    return 0;
}
