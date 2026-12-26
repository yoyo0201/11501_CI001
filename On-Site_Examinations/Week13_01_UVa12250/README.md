# Code Review Report:UVa 12250 - Language Detection

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12250
- **Problem Title:** Language Detection
- **Problem Link:** http://140.138.144.29/public/upload/e938f622be.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa12250F.cpp](./src/UVa12250F.cpp)
- **Source Code (Final/Accepted):** [src/UVa12250A.cpp](./src/UVa12250A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取單字直到遇到 `#` 結束。根據六種語言的拼字對應輸出 `ENGLISH`、`SPANISH`、`GERMAN`、`FRENCH`、`ITALIAN`、`RUSSIAN`，其他單字一律輸出 `UNKNOWN`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用 `while(cin >> s)` 讀取字串，遇到 `#` 就 `break`，再用一連串 `if / else if / else` 比對並輸出對應語言。

- What difficulty, risk, or ambiguity did you notice at the beginning?

在最後的 `else` 分支裡，忘記輸出 `"Case " << a << ": "` 前綴，也忘記將計數器 `a++`！

- Why was the initial idea insufficient or inefficient?

只要輸入出現不在清單中的單字，輸出就只有 `UNKNOWN` 而不是 `Case i: UNKNOWN`，而且下一組測資的編號也會少 1，造成 Wrong Answer。

### Final Strategy

- What method did you finally use?

修正 `else` 分支，補上 `"Case " << a << ": UNKNOWN"` 以及 `a++;`。

- Why does this method work?

所有 7 個分支（6 種語言與 `UNKNOWN`）都遵循完全一致的格式輸出並遞增 Case 編號。

- What edge cases did you consider?

未知單字（`UNKNOWN`）、連續多個未知單字、終止符號 `#`。

### Complexity Analysis

- **Time Complexity:** $O(t)$，每筆測資與最多 6 個固定字串比對。
- **Space Complexity:** $O(1)$（不計輸入單字長度，最多 14 字元）。
- Explain why these bounds satisfy the problem constraints.
常數次字串比對，效率極佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. a = 1
2. 當 while(cin >> s) 時重複：
3.   若 s == "#"，跳出迴圈
4.   依 s 比對 HELLO / HOLA / HALLO / BONJOUR / CIAO / ZDRAVSTVUJTE / 其他
5.   輸出 "Case " + a + ": " + 對應語言（或 UNKNOWN）並換行
6.   a++
7. 結束程式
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
    int a = 1;
    string s;
    while (cin >> s) {
        if (s == "#")
            break;
        if (s == "HELLO") {
            cout << "Case " << a << ": ENGLISH" << endl;
            a++;
        }
        else if (s == "HOLA") {
            cout << "Case " << a << ": SPANISH" << endl;
            a++;
        }
        else if (s == "HALLO") {
            cout << "Case " << a << ": GERMAN" << endl;
            a++;
        }
        else if (s == "BONJOUR") {
            cout << "Case " << a << ": FRENCH" << endl;
            a++;
        }
        else if (s == "CIAO") {
            cout << "Case " << a << ": ITALIAN" << endl;
            a++;
        }
        else if (s == "ZDRAVSTVUJTE") {
            cout << "Case " << a << ": RUSSIAN" << endl;
            a++;
        }
        else
            cout << "UNKNOWN" << endl;

    }

    return 0;
}
```

**Why it failed:**

`else` 分支只印出 `"UNKNOWN"`，漏掉了 `"Case " << a << ": "` 前綴，也漏掉了 `a++;`，導致該行格式錯誤且後續測資編號全部錯位。

### Correct Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    int a = 1;
    string s;
    while (cin >> s) {
        if (s == "#")
            break;
        if (s == "HELLO") {
            cout << "Case " << a << ": ENGLISH" << endl;
            a++;
        }
        else if (s == "HOLA") {
            cout << "Case " << a << ": SPANISH" << endl;
            a++;
        }
        else if (s == "HALLO") {
            cout << "Case " << a << ": GERMAN" << endl;
            a++;
        }
        else if (s == "BONJOUR") {
            cout << "Case " << a << ": FRENCH" << endl;
            a++;
        }
        else if (s == "CIAO") {
            cout << "Case " << a << ": ITALIAN" << endl;
            a++;
        }
        else if (s == "ZDRAVSTVUJTE") {
            cout << "Case " << a << ": RUSSIAN" << endl;
            a++;
        }
        else{
            cout << "Case " << a << ": UNKNOWN" << endl;
            a++;
        }

    }

    return 0;
}
```

**Why it works:**

補齊 `else` 分支的 `Case` 前綴與 `a++`，使每一筆測資都能正確編號並輸出。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `HELLO` / `HOLA` / `HALLO` / `BONJOUR` / `CIAO` / `ZDRAVSTVUJTE` | `Case 1: ENGLISH` ～ `Case 6: RUSSIAN` | `Case 1: ENGLISH` ～ `Case 6: RUSSIAN` | 測試全部 6 種語言 |
| Boundary case | `#` | （結束不輸出） | （結束不輸出） | 測試終止條件 |
| Edge case | `NIHAO` 接 `HELLO` | `Case 1: UNKNOWN` / `Case 2: ENGLISH` | `Case 1: UNKNOWN` / `Case 2: ENGLISH` | 測試未知語言不影響編號（初版失敗） |
| Stress case (if applicable) | 多筆連續未知字串 | 編號依序遞增皆為 `UNKNOWN` | 編號依序遞增皆為 `UNKNOWN` | 確認 `a++` 正確執行 |

Note any tests that initially failed and how the final solution resolved them.

初版遇到 `NIHAO` 會印出 `UNKNOWN` 且下筆 `HELLO` 仍編為 `Case 1: ENGLISH`；修正 `else` 分支後通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `else` 分支漏掉 `a++` | 所有分支皆執行 `a++` |
| Edge Cases | 未知字串導致編號錯位 | 正確處理未知字串 |
| Output Handling | `else` 輸出 `UNKNOWN` | `else` 輸出 `Case i: UNKNOWN` |
| Complexity | 時間 $O(t)$、空間 $O(1)$ | 時間 $O(t)$、空間 $O(1)$ |
| Code Quality | 重複寫了 7 次 `cout << "Case "...` 與 `a++` | 正確；若把共通的 `Case a: ` 與 `a++` 抽到 `if/else` 外，可杜絕漏寫 |

### Reflection

- **Root cause:** 在每個 `if/else` 分支重複撰寫相同的輸出前綴與 `a++`，最後一個 `else` 漏寫。
- **Lesson learned:** 重複出現的邏輯應該移到條件判斷之外只寫一次。
- **Next action:** 下次遇到輸出相同前綴的題目，在 `if/else` 外寫好 `cout << "Case " << a++ << ": ";`，而不是每個 `if/else` 都重寫一遍。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12250 - Language Detection | Gemini | 協助比對兩版差異、找出 `else` 分支漏寫前綴與 `a++`，並提出減少重複程式碼建議。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
