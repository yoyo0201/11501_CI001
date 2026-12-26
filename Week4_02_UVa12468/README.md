# Code Review Report:UVa 12468 - Zapping

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 12468
- **Problem Title:** Zapping
- **Problem Link:** http://140.138.144.29/public/upload/268c35c9f8.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/UVa12468A.cpp](./src/UVa12468A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

電視共有 0～99 共 100 個頻道。每次輸入起點頻道 `a` 與目標頻道 `b`，輸入 `-1 -1` 時結束，計算最少需要按幾次上下鍵才能從起點頻道切換到目標頻道。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

分別算出「不繞圈的距離」`c` 與「繞過 0/99 的距離」`d`，再輸出較小的那個值。

- What difficulty, risk, or ambiguity did you notice at the beginning?

因為頻道總數是 100（0 到 99），繞圈的公式是把較小的頻道加 100 再減掉較大的頻道，要注意不要誤寫成 99。

- Why was the initial idea insufficient or inefficient?

思路直接正確，一次通過（Accepted）。

### Final Strategy

- What method did you finally use?

用 `if-else` 求直接距離 `c = |a - b|`，並將較小值加 `100` 後相減得到繞圈距離 `d = 100 - |a - b|`，最後比較並輸出較小值。

- Why does this method work?

長度為 100 的環上任兩點只有順時針與逆時針兩種最短路徑，兩者距離之和必為 100，取最小值即為最少按鍵次數。

- What edge cases did you consider?

同頻道切換（`a == b`，距離為 0）、跨越 `0` 與 `99`（如 `0 99`）、結束條件 `-1 -1`。

### Complexity Analysis

- **Time Complexity:** 每筆測資 $O(1)$，整體 $O(t)$。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
每筆只有常數次加減與比較。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a >> b) 時重複：
2.   若 a == -1 && b == -1，跳出迴圈
3.   若 a > b，則 c = a - b, d = (b + 100) - a
4.   否則，c = b - a, d = (a + 100) - b
5.   輸出 min(c, d) 並換行
6. 結束程式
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
  int a,b,c,d;
  while(cin>>a>>b){
    if(a==b&&b==-1)
      break;
    if(a>b)
      c=a-b;
    else
      c=b-a;
    if(a>b){
      b=b+100;
      d=b-a;
    }
    else{
      a=a+100;
      d=a-b;
    }
    if(c>d)
      cout<<d<<endl;
    else
      cout<<c<<endl;
 
  }
  
  return 0;
}
```

**Why it works:**

完整計算環狀距離的兩種方向（直接與繞圈），並輸出較小值。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `3 9` | `6` | `6` | 測試直接切換較短的情況 |
| Boundary case | `0 99` | `1` | `1` | 測試繞過 0 與 99 邊界 |
| Edge case | `50 50` / `-1 -1` | `0` / （結束） | `0` / （結束） | 測試相同頻道與結束條件 |
| Stress case (if applicable) | `0 50` | `50` | `50` | 測試兩方向距離相等的最大步數 |

Note any tests that initially failed and how the final solution resolved them.

本題一次通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 分別計算 `c` 與 `d` 並取較小值 |
| Edge Cases | — | 正確處理 0/99 環狀邊界與同頻道 |
| Output Handling | — | 輸出最少步數並換行 |
| Complexity | — | 時間 $O(t)$、空間 $O(1)$ |
| Code Quality | — | 可改寫成 `int d = abs(a - b); cout << min(d, 100 - d) << endl;` 更簡潔且不修改輸入變數 |

### Reflection

- **Root cause:** 無失敗版本（一次通過）。
- **Lesson learned:** 環狀距離只要使用 `min(diff, N - diff)` 就可以一次解決，不用重複寫 `if(a>b)` 也不用修改原變數 `a, b`。
- **Next action:** 之後遇到兩數差值與取最小值，優先使用 `<cstdlib>`/`<algorithm>` 的 `abs()` 與 `min()`。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 12468 - Zapping | Gemini | 協助整理解題邏輯、提供 `abs` 與 `min` 精簡寫法建議並依範本產出報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
