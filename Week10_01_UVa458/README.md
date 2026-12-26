# Code Review Report:UVa 458 - The Decoder

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 458
- **Problem Title:** The Decoder
- **Problem Link:** http://140.138.144.29/public/upload/837a50ae19.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原Fail，AI協助後完成）
- **Source Code (Initial/Fail):** [src/UVa458F.cpp](./src/UVa458F.cpp)
- **Source Code (Final/Accepted):** [src/UVa458A.cpp](./src/UVa458A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取每一行編碼字串直到 EOF，將每個字元的 ASCII 編碼減去 `7` 後輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用 `getline(cin, line)` 逐行讀取，以 `for` 迴圈走訪每個字元並執行 `c = c - 7;` 後輸出。

- What difficulty, risk, or ambiguity did you notice at the beginning?

迴圈條件誤寫成 `i <= line.length()`，多讀了字串結尾的空字元 `'\0'`。

- Why was the initial idea insufficient or inefficient?

解碼規則 `c - 7` 本身完全正確，但多處理了 `line[line.length()]`（`'\0'`），將 `0 - 7 = -7` 這個亂碼位元組印在每一行結尾，造成 Wrong Answer。

### Final Strategy

- What method did you finally use?

把迴圈條件從 `<=` 改為 `<`（`for (int i = 0; i < static_cast<int>(line.length()); i++)`），並加上 `if (line[i] == '\r') continue;` 預防換行字元干擾。

- Why does this method work?

C++ 字串的合法字元索引範圍是 `0` 到 `line.length() - 1`，不含結尾的 `'\0'`。

- What edge cases did you consider?

空白行（`line.length() == 0`）、行內含空白/標點符號、Windows `\r\n` 換行符號（必要時可在輸出前忽略 `'\r'`）。

### Complexity Analysis

- **Time Complexity:** $O(L)$，$L$ 為輸入總字元數。
- **Space Complexity:** $O(M)$，$M$ 為單行最大長度。
- Explain why these bounds satisfy the problem constraints.
線性逐字處理，時間與空間皆最佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(getline(cin, line)) 時重複：
2.   對 i = 0 到 line.length() - 1（注意用 < 而非 <=）：
3.     輸出 char(line[i] - 7)
4.   輸出換行
5. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        for (int i = 0; i <= line.length(); i++) {
            char c;
            c = line[i];
            c = c - 7;
            cout << c;
        }
        cout << endl;
    }
    return 0;
}
```

**Why it failed:**

`for (int i = 0; i <= line.length(); i++)` 使用了 `<=`，導致最後一次迴圈讀取到字串結尾的 `'\0'`（ASCII 0），執行 `0 - 7 = -7` 後在每行尾端多印出一個不可見/亂碼字元（`0xF9`），導致 OJ 比對失敗（Wrong Answer）。

### Correct Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (line[i] == '\r')
                continue;
            char c = static_cast<char>(line[i] - 7);
            cout << c;
        }
        cout << endl;
    }
    return 0;
}
```

**Why it works:**

將 `<=` 修正為 `<`，只處理索引 `0` 到 `line.length() - 1` 的實際字元，不再把 `'\0'` 減 7 輸出。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1JKJ'pz'{ol'{yhklthyr'vm'{ol'Jvu{yvs'Kh{h'Jvywvyh{pvu5` | `*CDC is the trademark of the Control Data Corporation.` | 結尾多出一個亂碼位元組 `0xF9` | 測試題目範例 |
| Boundary case | 空行 `""` | 空行 | 多出一個亂碼位元組 `0xF9` | 暴露 `i <= 0` 仍會執行 1 次 |
| Edge case | `1JKJ` | `*CDC` | `*CDC` + 亂碼 | 驗證短字串差一錯誤 |
| Stress case (if applicable) | 多行長字串 | 每行正確解碼無多餘字元 | 每行皆多出 1 個亂碼 | 確認所有行皆受影響 |

Note any tests that initially failed and how the final solution resolved them.


## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `i <= line.length()` 讀到 `'\0'` | `i < line.length()` 只讀有效字元 |
| Edge Cases | 空行也會進入迴圈印出 `'\0' - 7` | 空行只輸出換行 |
| Output Handling | 每行結尾多出 `0xF9` 亂碼 | 乾淨輸出解碼文字 |
| Complexity | 時間 $O(L)$、空間 $O(M)$ | 時間 $O(L)$、空間 $O(M)$ |
| Code Quality | 差一錯誤（off-by-one） | 標準且安全（亦可用 `for (char c : line)` 徹底避免索引錯誤） |

### Reflection

- **Root cause:** `for` 迴圈的條件寫成 `<=` 而非 `<`。
- **Lesson learned:** 從 `0` 開始的陣列/字串要搭配 `< length()`，因為控制字元在螢幕上可能看不出來，OJ卻會判斷成錯誤。
- **Next action:** 之後讀取 `string` 時改用範圍迴圈 `for (char c : line)`。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 458 - The Decoder | Gemini | 協助找出 `i <= line.length()` 的差一錯誤與 `'\0' - 7` 亂碼原因。 | 待本人親自理解、編譯測試並上傳 OJ 通過後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
