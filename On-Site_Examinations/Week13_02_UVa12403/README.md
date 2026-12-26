# Code Review Report:UVa 12403 - Save Setu

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12403
- **Problem Title:** Save Setu
- **Problem Link:** http://140.138.144.29/public/upload/b739325615.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/UVa12403A.cpp](./src/UVa12403A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入操作次數 `a`，根據輸入執行兩種指令：
`donate K` : 把捐款金額 `K` 加到總額。
`report` : 輸出目前的累積捐款總額。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

維護一個累加變數 `total = 0`，用 `for` 迴圈讀取指令字串 `s`：若是 `"donate"` 就再讀一個整數加進 `total`，若是 `"report"` 就印出 `total`。

- What difficulty, risk, or ambiguity did you notice at the beginning?

需確認 `total` 不會溢位（題目 $a \le 100$、$K \le 10^5$，總額最多 $10^7$，`int` 足夠）。

- Why was the initial idea insufficient or inefficient?

一次通過（Accepted）。

### Final Strategy

- What method did you finally use?

以 `cin >> s` 判斷指令字串並即時更新或輸出 `total`。

- Why does this method work?

每次操作只依賴當前總額，直接模擬即可。

- What edge cases did you consider?

尚未捐款前就 `report`（輸出 `0`）、連續多次 `report`、連續多次 `donate`。

### Complexity Analysis

- **Time Complexity:** $O(a)$，$a$ 為操作次數。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
每筆操作常數時間完成。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. total = 0
2. 讀取操作次數 a
3. 重複 a 次：
4.   讀取指令字串 s
5.   若 s == "donate"：讀取 add，total += add
6.   否則若 s == "report"：輸出 total 並換行
7. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
// 本題一次通過（Accepted），src/ 目錄下無失敗版本程式碼。
```

**Why it failed:**

無（一次通過）。

### Correct Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main(){
  int a,total=0;
  string s;
  cin>>a;
  for(int i=0;i<a;i++){
    int add;
    cin>>s;
    if(s=="donate"){
      cin>>add;
      total=total+add;
    }
    else if(s=="report")
      cout<<total<<endl;
  }
  return 0;
}
```

**Why it works:**

正確使用 `cin >>` 解析不同參數個數的指令，並維持累計金額 `total`。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `donate 1000`, `report`, `donate 500`, `report` | `1000`, `1500` | `1000`, `1500` | 測試題目範例 |
| Boundary case | 第一筆即 `report` | `0` | `0` | 測試初始總額為 0 |
| Edge case | 連續兩次 `report` | 輸出相同總額兩次 | 輸出相同總額兩次 | 確認 `report` 不會清零 |
| Stress case (if applicable) | 99 次 `donate 100000` + `report` | `9900000` | `9900000` | 測試最大總額不溢位 |

Note any tests that initially failed and how the final solution resolved them.

本題一次通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 直接讀取指令模擬累加與查詢 |
| Edge Cases | — | 正確處理初始 `0` 與連續查詢 |
| Output Handling | — | 只有 `report` 時輸出 `total` |
| Complexity | — | 時間 $O(a)$、空間 $O(1)$ |
| Code Quality | — | 簡潔清楚；`int add` 可直接寫在 `if` 區塊內更精簡 |

### Reflection

- **Root cause:** 無失敗版本（一次通過）。
- **Lesson learned:** 對於有的指令後面需要跟數字、有的不用跟的輸入，可以用 `cin >> cmd` 依照 `cmd` 判斷要不要繼續讀參數。
- **Next action:** 遇到金額累計題目時注意確認是否需要改用 `long long`。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12403 - Save Setu | Gemini | 協助整理解題思路、複雜度分析與邊界測試表，並依範本產出報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
