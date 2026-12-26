# Code Review Report:UVa 11875 - Brick Game

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11875
- **Problem Title:** Brick Game
- **Problem Link:** http://140.138.144.29/public/upload/63764f9bcf.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/UVa11875A.cpp](./src/UVa11875A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `a`，每組先輸入奇數人數 `b` ，再輸入已遞增或遞減排序的 `b` 位隊員的年齡。選出年齡位於正中央的隊員擔任隊長，並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

題目保證輸入的年齡已經由小到大或由大到小排序，而且 `b` 是奇數，所以把年齡存進陣列後直接取索引 `b / 2` 就是中位數。

- What difficulty, risk, or ambiguity did you notice at the beginning?

幾乎沒有邏輯難點，只要注意輸出格式 `Case i: ` 的冒號與空白，且 `int age[b];` 屬於非標準 C++ 的 VLA（可改用 `vector<int>`）。

- Why was the initial idea insufficient or inefficient?

一次通過（Accepted）。

### Final Strategy

- What method did you finally use?

用 `for` 迴圈讀入 `b` 個年齡存到 `age`，直接計算 `c = b / 2` 並輸出 `age[c]`。

- Why does this method work?

對已排序的奇數長度陣列（0-based），正中間元素的索引必為 `b / 2`（無論升冪或降冪皆相同）。

- What edge cases did you consider?

年齡由大到小排序、最小人數 `b = 3`、最大人數 `b = 9`（皆能直接取 `age[b/2]`）。

### Complexity Analysis

- **Time Complexity:** $O(\sum b)$，每筆年齡讀入一次。
- **Space Complexity:** $O(b)$（儲存陣列 `age`；其實也可邊讀邊判斷 `j == b/2` 降為 $O(1)$）。
- Explain why these bounds satisfy the problem constraints.
$b < 11$，時間與空間皆極小。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 a
2. 對 i = 1 到 a：
3.   讀取人數 b
4.   宣告陣列 age[b]
5.   對 j = 0 到 b - 1：讀取 age[j]
6.   c = b / 2
7.   輸出 "Case " + i + ": " + age[c] 並換行
8. 結束程式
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
using namespace std;

int main(){
  int a,i;
  cin>>a;
  for(i=1;i<=a;i++){
    int b;
    cin>>b;
    int age[b];
    for(int j=0;j<b;j++){
      cin>>age[j];
    }
    int c=b/2;
    cout<<"Case "<<i<<": "<<age[c]<<endl;
  }
  return 0; 
}
```

**Why it works:**

題目保證輸入已排序且人數為奇數，因此索引 `b / 2` 必定指向中位數年齡。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `5 19 18 17 16 15` | `Case 1: 17` | `Case 1: 17` | 測試題目遞減範例 |
| Boundary case | `3 11 12 13` | `Case 1: 12` | `Case 1: 12` | 測試最小奇數人數 `3` |
| Edge case | `5 11 12 15 18 20` | `Case 1: 15` | `Case 1: 15` | 測試遞增排序 |
| Stress case (if applicable) | `9 11 12 13 14 15 16 17 18 19` | `Case 1: 15` | `Case 1: 15` | 測試最大奇數人數 `9` |

Note any tests that initially failed and how the final solution resolved them.

本題一次通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 直接讀入已排序陣列並取 `age[b/2]` |
| Edge Cases | — | 遞增、遞減皆適用 |
| Output Handling | — | 符合 `Case i: x` 格式 |
| Complexity | — | 時間 $O(\sum b)$、空間 $O(b)$ |
| Code Quality | — | 乾淨俐落；建議將 VLA `int age[b]` 改為 `vector<int> age(b)` |

### Reflection

- **Root cause:** 無失敗版本（一次通過）。
- **Lesson learned:** 題目的輸出已經排序好，沒必要寫排序的程式碼。
- **Next action:** 需要動態大小陣列時，使用 `std::vector` 取代 `int age[b]`。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11875 - Brick Game | Gemini | 協助整理解題思路、複雜度分析並提醒 VLA 改用 `vector`。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
