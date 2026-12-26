# Code Review Report:UVa 11461 - Square Numbers

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11461
- **Problem Title:** Square Numbers
- **Problem Link:** http://140.138.144.29/public/upload/2161bf4c12.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/UVa11461A.cpp](./src/UVa11461A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

每行輸入兩個正整數 `a` 與 `b`（皆為 `0` 時結束），計算區間`a`到`b`到內共有幾個完全平方數並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

與其逐一檢查 `a` 到 `b` 之間的每個整數，不如直接枚舉平方根 `i = 1..320`，看 `i*i` 是否落在 `[a, b]` 裡面。

- What difficulty, risk, or ambiguity did you notice at the beginning?

必須確保上限涵蓋題目最大值 $b \le 100000$（$316^2 = 99856$、$317^2 = 100489$，因此枚舉到 `320` 足夠）。

- Why was the initial idea insufficient or inefficient?

此想法效率很好，一次通過（Accepted）。

### Final Strategy

- What method did you finally use?

每組測資歸零計數器 `c`，用單層迴圈枚舉 `i` 從 `1` 到 `320`，若 `a <= i*i && i*i <= b` 就把 `c` 加 1。

- Why does this method work?

完全平方數在 $[1, 100000]$ 內只有 316 個，直接枚舉平方根既不會漏掉 `a == b == 1` 的邊界情況，也比雙層迴圈快得多。

- What edge cases did you consider?

端點本身就是平方數（`a = 1, b = 1`、`a = 1, b = 4`）、區間內沒有平方數（`a = 2, b = 3`）、結束條件 `0 0`。

### Complexity Analysis

- **Time Complexity:** 每筆測資固定執行 320 次，可視為 $O(\sqrt{B})$（此處 $B = 100000$，即常數時間）。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
即使有很多組測資，每組只跑 320 次整數乘法，遠低於時間限制（補充：也能用 `floor(sqrt(b)) - ceil(sqrt(a)) + 1` 做到 $O(1)$，但整數枚舉完全沒有浮點誤差風險）。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a >> b) 時重複：
2.   c = 0
3.   若 a == 0 && b == 0，跳出迴圈
4.   對 i = 1 到 320：
5.     is = i * i
6.     若 is >= a 且 is <= b，則 c++
7.   輸出 c 並換行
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

無（一次通過）。值得注意與第 8 週期中考的 `Week8_02_UVa11461` 雙層迴圈版本對照：本週單層枚舉 `i*i` 不僅更快，也避免漏掉 `b = 1` 的邊界。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int a,b,i,is,c;
  while(cin>>a>>b){
    c=0;
  	if(a==b&&b==0)
      break;
    for(i=1;i<=320;i++){
      is=i*i;
      if(is>=a&&is<=b)
        c=c+1;
    }
    cout<<c<<endl;
  }
  return 0;
}
```

**Why it works:**

所有 $1 \le x \le 100000$ 內的完全平方數皆可表為 $i^2$（$1 \le i \le 316 \le 320$），直接檢查範圍即可正確計數且沒有浮點數誤差。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1 4` / `1 10` | `2` / `3` | `2` / `3` | 測試基本範例 |
| Boundary case | `1 1` | `1` | `1` | 測試最小區間且端點為平方數 |
| Edge case | `2 3` / `0 0` | `0` / （結束） | `0` / （結束） | 測試無平方數與終止條件 |
| Stress case (if applicable) | `1 100000` | `316` | `316` | 測試最大範圍 |

Note any tests that initially failed and how the final solution resolved them.

本題一次通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 直接枚舉平方根 `i = 1..320` |
| Edge Cases | — | 完整涵蓋 `1 1` 與 `1 100000` |
| Output Handling | — | 輸出個數並換行 |
| Complexity | — | 時間 $O(\sqrt{B})$（常數 320 次）、空間 $O(1)$ |
| Code Quality | — | 簡潔明確；可加上 `if (is > b) break;` 提前結束迴圈 |

### Reflection

- **Root cause:** 無失敗版本（一次通過）。
- **Lesson learned:** 反過來從答案驗證輸入比直接對比每個數字快很多。
- **Next action:** 考試時遇到類似的題目可以沿用這個單層迴圈寫法，避免退回雙層暴力法。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11461 - Square Numbers | Gemini | 協助分析複雜度與對照期中考版本差異，並依範本整理報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
