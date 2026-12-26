# Code Review Report:UVa 272 - TeX Quotes

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 272
- **Problem Title:** TeX Quotes
- **Problem Link:** http://140.138.144.29/public/upload/d7a554f848.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原Fail，AI協助後完成）
- **Source Code (Initial/Fail):** [src/UVa272F.cpp](./src/UVa272F.cpp)
- **Source Code (Final/Accepted):** [src/UVa272A.cpp](./src/UVa272A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取多行文章直到 EOF，將雙引號依序替換，奇數次換成兩個反引號 ``` `` ```，偶數次換成兩個單引號 `''`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

宣告旗標 `count = 0`（放在 `while` 外面以跨行延續），用 `getline(cin, line)` 讀每一行，遇到 `"` 時根據 `count` 是 `0` 或 `1` 輸出 ``` `` ``` 或 `''` 並切換 `count`。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. **差一錯誤（關鍵 bug）：** 跟上一題 `UVa 458` 一樣，寫成 `for(int i=0; i<=line.length(); i++)`，多印出字串結尾的空字元 `'\0'`！
2. **結構不易維護：** 使用兩個連續的 `if`（靠著修改 `c` 才僥倖沒同時觸發第二個 `if`），再加上結尾統一 `cout << c;` 來輸出第二個引號，閱讀與除錯風險很高。

- Why was the initial idea insufficient or inefficient?

`i <= line.length()` 會在每行末尾多輸出一個 `'\0'`（ASCII 0），導致 OJ 判 Wrong Answer；此外用魔法數字 `c = 39` 代表單引號 `'\''` 也不夠直觀。

### Final Strategy

- What method did you finally use?

把迴圈條件改為 `i < static_cast<int>(line.length())`，忽略 `'\r'`，並用清楚的 `if / else` 結構直接輸出 `"``"`、`"''"` 或原字元 `line[i]`。

- Why does this method work?

完全不會讀到 `'\0'`，且用 `bool open = true;` 搭配 `if / else if / else` 明確切換狀態，不會依賴修改 `c` 的副作用。

- What edge cases did you consider?

跨行配對引號、一行內有多組引號、空行、文字原本含單引號 `'`。

### Complexity Analysis

- **Time Complexity:** $O(L)$，$L$ 為輸入總字元數。
- **Space Complexity:** $O(M)$，$M$ 為單行最大長度。
- Explain why these bounds satisfy the problem constraints.
線性走訪每個字元即可完成替換。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. open = true
2. 當 while(getline(cin, line)) 時重複：
3.   對 i = 0 到 line.length() - 1（使用 < 而非 <=）：
4.     若 line[i] == '"'：
5.       若 open 為真，輸出 "``"
6.       否則輸出 "''"
7.       open = !open
8.     否則輸出 line[i]
9.   輸出換行
10. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main(){
  string line;
  int count=0;
  while(getline(cin,line)){
    for(int i=0;i<=line.length();i++){
      char c;
      c=line[i];
      if(c=='"'&&count==0){
        c='`';
        cout<<c;
        count++;
      }
      if(c=='"'&&count==1){
        c=39;
        cout<<c;
        count--;
      }
      cout<<c;
    }
    cout<<endl;
  }
  return 0;
}
```

**Why it failed:**

1. **主要原因：** `for(int i=0; i<=line.length(); i++)` 多讀一次結尾的 `'\0'`，並直接 `cout << c;` 把不可見的 null byte 印在每行尾端，導致 OJ 判 Wrong Answer。
2. **可讀性與風險：** 兩個 `if` 沒用 `else if`（僅靠修改 `c = '`'` 恰好避開第二個 `if`），且用 `c = 39` 魔法數字與重複輸出方式相當容易看錯。

### Correct Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    bool open = true;
    while (getline(cin, line)) {
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (line[i] == '\r')
                continue;
            if (line[i] == '"') {
                if (open) {
                    cout << "``";
                } else {
                    cout << "''";
                }
                open = !open;
            } else {
                cout << line[i];
            }
        }
        cout << endl;
    }
    return 0;
}
```

**Why it works:**

修正迴圈上界 `<` 徹底避免印出 `'\0'`；將狀態切換與輸出集中在同一個 `if (line[i] == '"')` 區塊內，邏輯清楚且跨行狀態穩定維持。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `"To be or not to be," quoth the Bard.` | ``` ``To be or not to be,'' quoth the Bard. ``` | 行尾多出 `'\0'` | 測試單行成對引號替換 |
| Boundary case | 空行 `""` | 空行 | 多出 `'\0'` | 暴露 `<=` 差一錯誤 |
| Edge case | 兩行：`"Hello` / `world!"` | ``` ``Hello ``` / ``` world!'' ``` | 每行尾端多出 `'\0'` | 測試跨行狀態延續 |
| Stress case (if applicable) | `""` 連續空引號 | ``` ``'' ``` | 行尾多出 `'\0'` | 測試相鄰雙引號 |

Note any tests that initially failed and how the final solution resolved them.

與 `UVa 458` 犯了完全相同的 `i <= line.length()` 差一錯誤！已建立 `src/UVa272A.cpp` 改正為 `<`、忽略 `'\r'` 並改用 `if / else`，待本人編譯並上傳 OJ 驗證。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 兩個連續 `if` 搭配修改 `c` 與最後統一輸出 | `if / else` 搭配 `bool open` 旗標 |
| Edge Cases | `i <= line.length()` 印出 `'\0'` | `i < line.length()` 不越界 |
| Output Handling | 每行多出不可見的 null byte | 精準輸出 ``` `` ```、`''` 與原字元 |
| Complexity | 時間 $O(L)$、空間 $O(M)$ | 時間 $O(L)$、空間 $O(M)$ |
| Code Quality | 含魔法數字 `39`、邏輯仰賴副作用 | 結構直觀、易讀易維護 |

### Reflection

- **Root cause:** 把 `i < line.length()` 寫成 `i <= line.length()`。
- **Lesson learned:** `'\0'` 在畫面上看不出來，因此以為輸出正確。
- **Next action:** 遇到類似題目改用範圍迴圈 `for (char c : line)` 。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 272 - TeX Quotes | Gemini | 協助找出 `i <= line.length()` 輸出 `'\0'` 的原因、分析 `if` 寫法風險。 | 待本人親自理解、編譯測試並上傳 OJ 通過後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
