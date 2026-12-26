# Code Review Report:UVa 11677 - Alarm Clock

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11677
- **Problem Title:** Alarm Clock
- **Problem Link:** http://140.138.144.29/public/upload/e900086718.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/UVa11677A.cpp](./src/UVa11677A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

每行輸入四個整數，分別代表兩段時間，四個數皆為 `0` 時結束。計算兩段時間之間有幾分鐘並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

把兩個時間都先換算成「從 00:00 算起的總分鐘數」，直接相減；如果鬧鐘時間比目前時間早（結果為負），表示跨過午夜，再加上一天的分鐘數 `1440`。

- What difficulty, risk, or ambiguity did you notice at the beginning?

跨日（例如 `23:59` 到 `00:34`）以及同時同分但鬧鐘分鐘較小（例如 `21:33` 到 `21:10`）的情況最容易算錯，如果分開減小時與分鐘會需要處理借位。

- Why was the initial idea insufficient or inefficient?

直接轉換成總分鐘數非常簡潔，一次就通過（Accepted）。

### Final Strategy

- What method did you finally use?

`first = a*60 + b`、`second = c*60 + d`、`e = second - first`，若 `e < 0` 則 `e = e + 1440`。

- Why does this method work?

統一單位成分鐘後，時間差變成單純整數減法，跨日只需加一個週期（$24 \times 60 = 1440$ 分鐘）即可。

- What edge cases did you consider?

跨午夜（`23 59 0 34`）、同小時但鬧鐘較早（`21 33 21 10`）、結束條件（`0 0 0 0`）。

### Complexity Analysis

- **Time Complexity:** 每筆測資 $O(1)$，整體 $O(t)$（$t$ 為測資行數）。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
每筆只做常數次加減乘運算。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a >> b >> c >> d) 時重複：
2.   若 a == 0 && b == 0 && c == 0 && d == 0，跳出迴圈
3.   first = a * 60 + b
4.   second = c * 60 + d
5.   e = second - first
6.   若 e < 0，則 e = e + 1440
7.   輸出 e 並換行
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
  int a,b,c,d,first,second,e;
  while(cin>>a>>b>>c>>d){
  	if(a==b&&b==c&&c==d&&d==0)
      break;
    first=a*60+b;
    second=c*60+d;
    e=second-first;
    if(e<0)
      e=e+1440;
    cout<<e<<endl;
  }
	 
  return 0;
}
```

**Why it works:**

將時、分統一換算成分鐘數，完全避免時分借位錯誤；跨日情形以 `+ 1440` 正確修正。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1 5 3 5` | `120` | `120` | 測試同日基本情況 |
| Boundary case | `0 0 0 0` | （結束不輸出） | （結束不輸出） | 測試終止條件 |
| Edge case | `23 59 0 34` | `35` | `35` | 測試跨午夜 |
| Stress case (if applicable) | `21 33 21 10` | `1417` | `1417` | 測試同小時但跨日（接近 24 小時） |

Note any tests that initially failed and how the final solution resolved them.

本題一次通過。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 統一換算為總分鐘數後相減 |
| Edge Cases | — | 跨午夜時透過 `if(e<0) e+=1440` 修正 |
| Output Handling | — | 輸出分鐘差並換行 |
| Complexity | — | 時間 $O(t)$、空間 $O(1)$ |
| Code Quality | — | 結構清楚；變數命名可改為 `h1, m1, h2, m2` 更易讀 |

### Reflection

- **Root cause:** 無失敗版本（一次通過）。
- **Lesson learned:** 把複合單位（時、分）統一轉換成最小單位（分）計算，可以大幅減少判斷與錯誤。
- **Next action:** 之後遇到日期、角度、時間差等週期性題目，優先採用「統一單位 + 模數/週期修正」的思路，並使用較有意義的變數名稱。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11677 - Alarm Clock | Gemini | 協助整理解題思路、複雜度說明、變數命名建議並依範本產出報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
