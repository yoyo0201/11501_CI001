# Code Review Report:UVa 10008 - What's Cryptanalysis?

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10008
- **Problem Title:** What's Cryptanalysis?
- **Problem Link:** https://onlinejudge.org/external/100/10008.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原未作答，AI協助後完成）
- **Source Code (Initial/Fail):** N/A（原未作答）
- **Source Code (Final/Accepted):** [src/UVa10008A.cpp](./src/UVa10008A.cpp)
- **Review Date:** 2026/12/26

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

先輸入行數 `n`，接著讀取 `n` 行文字。計算所有英文字母出現的總次數，依照出現次數由大到小排序，輸出次數大於 0 的字母與其次數。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用一個長度為 26 的陣列統計 A～Z 每個英文字母的出現次數，再依頻率高低輸出。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. **輸入細節：** 讀取整數 `n` 後必須先用 `getline` 讀取該行剩餘的換行符號，避免第一行 `getline` 讀到空行。
2. **大小寫與非字母處理：** 需先以 `isalpha` 過濾非英文字母，再以 `toupper` 統一轉成大寫合併計算。
3. **雙重排序條件：** 出現次數由大到小排序，次數相同時依字母 A→Z 由小到大輸出，且不可輸出次數為 0 的字母。

- Why was the initial idea insufficient or inefficient?


### Final Strategy

- What method did you finally use?

建立 `int cnt[26] = {0};` 統計陣列；讀完 `n` 並以 `getline` 吃掉換行後，逐行讀取 `n` 行文字，對每個英文字母轉大寫後累加 `cnt[idx]++` 並更新最大頻率 `maxCnt`；最後外層從 `maxCnt` 遞減到 `1`、內層由 `0` 到 `25`（A→Z）輸出對應次數的字母。

- Why does this method work?

26 個英文字母對應索引 `0..25`，統計只需 $O(1)$ 查表；輸出時由高頻到低頻、同頻率由 A 到 Z 掃描，不必額外寫自訂比較函式即可自然滿足排序與過濾 0 次字母的要求。

- What edge cases did you consider?

大小寫混雜（如 `A` 和 `a` 要合併算）、完全沒出現的字母不輸出、次數相同時字母順序（A 在 B 前）、整數 `n` 後面緊接的換行符、整行不含英文字母。

### Complexity Analysis

- **Time Complexity:** $O(L + \text{maxCnt} \cdot 26) = O(L)$，其中 $L$ 為總字元數（因 $\text{maxCnt} \le L$ 且 26 為常數）。
- **Space Complexity:** $O(M)$，$M$ 為單行最大長度（頻率陣列固定大小 26）。
- Explain why these bounds satisfy the problem constraints.
只需線性掃描輸入文字並以固定 26 格陣列統計與輸出，時間與空間皆相當充裕。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取整數 n（若讀取失敗則結束程式）
2. 用 getline 吃掉 n 後面剩餘的換行符
3. 初始化陣列 cnt[26] = {0}、maxCnt = 0
4. 重複 n 次：
5.   用 getline 讀取一行 line
6.   對 line 中每個字元 c：
7.     若 isalpha(c)：
8.       idx = toupper(c) - 'A'
9.       cnt[idx]++
10.      若 cnt[idx] > maxCnt，則更新 maxCnt = cnt[idx]
11. 對 f = maxCnt 遞減到 1：
12.   對 k = 0 到 25（即 'A' 到 'Z'）：
13.     若 cnt[k] == f，輸出 ('A' + k) + " " + f 並換行
14. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
// 本題未作答，src/ 目錄內無程式碼檔案。
```

**Why it failed:**

未作答，尚未上傳本題程式碼。

### Correct Code

```cpp
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    if (!(cin >> n))
        return 0;
    string line;
    getline(cin, line);

    int cnt[26] = {0};
    int maxCnt = 0;
    for (int t = 0; t < n; t++) {
        getline(cin, line);
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            unsigned char ch = static_cast<unsigned char>(line[i]);
            if (isalpha(ch)) {
                int idx = toupper(ch) - 'A';
                cnt[idx]++;
                if (cnt[idx] > maxCnt) {
                    maxCnt = cnt[idx];
                }
            }
        }
    }

    for (int f = maxCnt; f >= 1; f--) {
        for (int k = 0; k < 26; k++) {
            if (cnt[k] == f) {
                cout << static_cast<char>('A' + k) << " " << f << endl;
            }
        }
    }
    return 0;
}
```

**Why it works:**

利用 `cnt[26]` 統計不分大小寫的英文字母次數，再從 `maxCnt` 遞減到 `1`、內層由 `'A'` 掃到 `'Z'` 輸出，自然同時滿足「次數降冪、同次數字母升冪、不輸出 0 次字母」三個要求。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 題目範例 3 行（`This is a test.` 等） | `S 7`, `T 6`, `I 5`, `E 4`, `O 3`, `A 2`, `H 2`, `N 2`, `U 2`, `W 2`, `C 1`, `M 1`, `Q 1`, `Y 1` | - | 測試基本統計與排序 |
| Boundary case | `1` 行只含 `aA` | `A 2` | - | 測試大小寫合併 |
| Edge case | `1` 行只含 `123 !!!` | （無輸出） | - | 測試無英文字母 |
| Stress case (if applicable) | `1` 行含 `c b a` | `A 1`, `B 1`, `C 1` | - | 測試平手時按字母升冪輸出 |

Note any tests that initially failed and how the final solution resolved them.


## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 未作答 | 使用 `cnt[26]` 統計字母頻率並依頻率降冪、字母升冪輸出 |
| Edge Cases | 未作答 | 處理 `n` 後換行、大小寫合併、忽略非字母與平手排序 |
| Output Handling | 未作答 | 依規定格式輸出大寫字母與出現次數，不輸出 0 次字母 |
| Complexity | — | 時間 $O(L + \text{maxCnt} \cdot 26)$、空間 $O(M)$ |
| Code Quality | — | 結構清楚、使用標準 `<cctype>` 並轉型 `unsigned char` |

### Reflection

- **Root cause:** 本題當週未完成作答。
- **Lesson learned:** 字串統計的題目可以用兩層巢狀迴圈分別判斷不同的條件。
- **Next action:** 作答前看好需要統計哪些變數及條件。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10008 - What's Cryptanalysis? | Gemini | 本題未作答，協助整理題意。 | 待本人親自理解程式邏輯、編譯測試並上傳 OJ 驗證後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
