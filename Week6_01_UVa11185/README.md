# Code Review Report:UVa 11185 - Ternary

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11185
- **Problem Title:** Ternary
- **Problem Link:** http://140.138.144.29/public/upload/4fda087ade.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原本Fail，AI協助後完成）
- **Source Code (Initial/Fail):** [src/UVa11185F.cpp](./src/UVa11185F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11185A.cpp](./src/UVa11185A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取十進位非負整數 `a`，若 `a < 0` 就結束。將每個 `a` 轉換成三進位字串並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

先用一次 `while` 迴圈算出轉成三進位後的位數 `n`，宣告長度為 `n` 的陣列 `b[n]`，再從後往前填入 `a % 3` 最後依序印出。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. 當 `t == 1` 時提早 `break`，少算了最高位數 `1`。
2. 當輸入 `a == 0` 時，`n` 為 `0`，宣告 `int b[0]` 屬於未定義行為，而且什麼都沒印出來。
3. `if(c==2) t--;` 與 `if(c==2) a=a-1;` 是多餘的（整數除法會自動捨去餘數）。
4. `int b[n];` 為非標準 C++ 的 VLA（可變長度陣列），改用 `vector<int>` 或 `string` 更安全。

- Why was the initial idea insufficient or inefficient?

計算位數的迴圈少算一位，導致所有需要進位到最高位為 `1` 的數字（例如 `3`、`4`、`9`）都漏印最高位；且 `0` 會輸出空白行。

### Final Strategy

- What method did you finally use?

先特判 `a == 0` 直接輸出 `0`；否則用 `vector<int>` 在 `while(a > 0)` 迴圈內不斷 `push_back(a % 3)` 再 `a /= 3`，最後反向輸出即可。

- Why does this method work?

不必先預估位數 `n`，完全避免 `n` 算錯或 `b[0]` 未定義行為，也不需要處理多餘的前導零。

- What edge cases did you consider?

`a = 0`（必須輸出 `0`）、`a = 1`、`a = 3`（`10`）、`a < 0`（結束）、大整數（題目上限 $10^9$）。

### Complexity Analysis

- **Time Complexity:** 每筆測資 $O(\log_3 a)$，最多約 19 位三進位數字。
- **Space Complexity:** $O(\log_3 a)$，用 `vector<int>` 儲存每位數。
- Explain why these bounds satisfy the problem constraints.
$a \le 10^9 < 3^{19}$，迴圈最多執行 19 次。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a) 且 a >= 0 時重複：
2.   若 a == 0，輸出 "0" 並換行，繼續下一筆
3.   建立空容器 digits
4.   當 a > 0 時重複：
5.     將 a % 3 加入 digits
6.     a = a / 3
7.   反向輸出 digits 中所有元素並換行
8. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int a,i,n,t,c,d,f=0;
  while(cin>>a){
  	if(a<0)
      break;
    n=0;
    t=a;
    while(t>=1){
      c=t%3;
      if(c==2)
        t--;
      t=t/3;
      n=n+1;
      if(t==1)
        break;
    }
    int b[n];
    for(i=n-1;i>=0;i--){
      c=a%3;
      b[i]=a%3;
      if(c==2)
        a=a-1;
      a=a/3;
    }
    for(i=0;i<=n-1;i++){
      if(b[0]==0&&i==0)
        f++;
      else
      cout<<b[i];
    }
    cout<<endl;
  }
  
  return 0;  
}
```

**Why it failed:**

1. `if(t==1) break;` 提早結束計數，例如 `a = 3` 時 `t` 除以 3 變成 `1` 就跳出，得到 `n = 1`（應為 `2`），最後把最高位 `1` 截斷。
2. `a = 0` 時 `n = 0`，`int b[0]` 為未定義行為，且輸出空行而不是 `0`。
3. `int b[n]` 是非標準 VLA；`if(c==2) t--;` 多餘；輸出時 `if(b[0]==0 && i==0)` 無法正確解決位數計算錯誤。

### Correct Code

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long a;
    while (cin >> a && a >= 0) {
        if (a == 0) {
            cout << 0 << endl;
            continue;
        }
        vector<int> digits;
        while (a > 0) {
            digits.push_back(a % 3);
            a /= 3;
        }
        for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
            cout << digits[i];
        }
        cout << endl;
    }
    return 0;
}
```

**Why it works:**

使用 `vector<int>` 動態儲存 `a % 3` 並不斷執行 `a /= 3` 直到 `a == 0`，再由高到低反向輸出；並獨立處理 `a == 0` 的特例。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `10` | `101` | 錯誤（位數計算與截斷異常） | 測試基本三進位轉換 |
| Boundary case | `0` | `0` | 空白行（`n = 0`，`b[0]` 未定義） | 測試最小值 `0` |
| Edge case | `3` / `4` | `10` / `11` | `n` 被 `if(t==1) break` 少算 1 位 | 暴露提早 `break` 造成的最高位遺失 |
| Stress case (if applicable) | `1000000000` | `2120200200021010001` | 待編譯／提交 OJ 驗證 | 測試題目上限大整數 |

Note any tests that initially failed and how the final solution resolved them.

已建立 `src/UVa11185A.cpp`（修正原 `UVa11185F.cpp` 的 `a == 0` 與提早 `break` 問題）；因本機未安裝 `g++`，待本人編譯並上傳 OJ 驗證後填入實際測試結果。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 先算位數 `n`（含錯誤 `break`），再用 VLA 反填 | 直接用 `vector<int>` 收集餘數後反向輸出 |
| Edge Cases | 漏掉 `a == 0`，`t == 1` 提早跳出 | 特判 `a == 0`，完整處理所有非負整數 |
| Output Handling | 前導零特判掩蓋邏輯錯誤 | 無需前導零特判 |
| Complexity | 時間 $O(\log_3 a)$、空間 $O(\log_3 a)$ | 時間 $O(\log_3 a)$、空間 $O(\log_3 a)$ |
| Code Quality | 非標準 VLA、未使用變數 `d`、多餘 `c==2` 扣減 | 標準 C++、邏輯簡潔易懂 |

### Reflection

- **Root cause:** 設錯停止條件（`if(t==1) break`），且忘記考慮 `a == 0`。
- **Lesson learned:** 進位制轉換只要用 `vector` 或 `string` 持續除基數收集餘數，再反向輸出，就不會算錯位數。
- **Next action:** 養成獨立檢查輸入為 `0` 的習慣。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11185 - Ternary | Gemini | 協助診斷 `UVa11185F.cpp` 的位數計算錯誤、未定義行為與 `a == 0` 漏判 | 待本人親自理解、編譯測試並上傳 OJ 通過後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [ ] The problem information, source-code links, and submission result are accurate.
- [ ] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [ ] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
