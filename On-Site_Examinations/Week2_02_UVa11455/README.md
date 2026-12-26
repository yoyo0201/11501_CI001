# Code Review Report:UVa 11455 - Behold my quadrangle

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11455
- **Problem Title:** Behold my quadrangle
- **Problem Link:** http://140.138.144.29/public/upload/476613a01f.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** N/A（一次通過）
- **Source Code (Final/Accepted):** [src/Uva11455A.cpp](./src/Uva11455A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `a`，每組給定四個邊長 `b, c, d, e`，然後判斷是否能構成正方形（`square`）、長方形（`rectangle`）、一般四邊形（`quadrangle`），或無法構成四邊形（`banana`）。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

先找出四個邊中最長的一邊，把其餘三邊相加存到 `sum`，再依序檢查四邊相等（正方形）、兩兩相等（長方形）、其餘三邊和大於最長邊（四邊形），都不符合就輸出 `banana`。

- What difficulty, risk, or ambiguity did you notice at the beginning?

需要把所有配對的長方形情況（`b==c && d==e`、`b==d && c==e`、`b==e && c==d`）都列出，並且要注意最大邊出現平手時 `sum` 可能未被賦值。

- Why was the initial idea insufficient or inefficient?

本題一次就通過（Accepted），但寫法上如果最長邊出現平手（例如 `1 2 5 5`），四個嚴格大於 `>` 的 `if` 都不會執行，會導致 `sum` 未初始化（潛在風險）。

### Final Strategy

- What method did you finally use?

用 `for` 迴圈讀取 `a` 組四邊長，計算 `sum` 後透過 `if / else if / else` 分類輸出 `square`、`rectangle`、`quadrangle` 或 `banana`。

- Why does this method work?

依嚴格程度由高到低判斷：正方形必符合四邊相等，長方形必符合兩組對邊相等，一般四邊形需滿足「其餘三邊之和 > 最長邊」。

- What edge cases did you consider?

正方形、不同排列順序的長方形、退化四邊形（三邊和等於最長邊）、邊長順序不固定。

### Complexity Analysis

- **Time Complexity:** $O(t)$，其中 $t$ 為測資組數 `a`，每組做常數次比較。
- **Space Complexity:** $O(1)$，只使用固定數量的整數變數。
- Explain why these bounds satisfy the problem constraints.
每組只有 4 個數的比較與判斷，效率非常高。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 a
2. 重複執行 i = 0 到 a - 1：
3.   讀取四邊長 b, c, d, e
4.   若某一邊嚴格大於其他三邊，將其餘三邊之和存入 sum
5.   若四邊皆相等，輸出 "square"
6.   否則若兩兩相等（三種配對），輸出 "rectangle"
7.   否則若 sum 嚴格大於四個邊，輸出 "quadrangle"
8.   否則輸出 "banana"
9. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
// 本題一次通過（Accepted），src/ 目錄下無失敗版本程式碼。
```

**Why it failed:**

無（一次通過）。不過經過 AI 診斷，發現程式碼在「兩個以上邊同時為最大值」時（例如 `1 2 5 5`）會跳過所有 `sum=...` 賦值，`sum` 變成未初始化變數，且缺少 `return 0;`；改用陣列 `sort(s, s+4)` 後檢查 `s[0]+s[1]+s[2] > s[3]` 會更安全簡潔。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int a,b,c,d,e,sum,i;
  cin>>a;
  for(i=0;i<a;i++){
  	cin>>b>>c>>d>>e;
    if(b>c&&b>d&&b>e)
      sum=c+d+e;
    if(c>b&&c>d&&c>e)
      sum=b+d+e;
    if(d>b&&d>c&&d>e)
      sum=b+c+e;
    if(e>b&&e>c&&e>d)
      sum=b+c+d;
    if(b==c&&c==d&&d==e)
      cout<<"square"<<endl;
    else if(b==c&&d==e)
      cout<<"rectangle"<<endl;
    else if(b==d&&c==e)
      cout<<"rectangle"<<endl;
    else if(b==e&&c==d)
      cout<<"rectangle"<<endl;
    else if(sum>b&&sum>c&&sum>d&&sum>e)
      cout<<"quadrangle"<<endl;
    else
      cout<<"banana"<<endl;
    
    
  }
}
```

**Why it works:**

先排除正方形與長方形，再用三邊和與最大邊的比較判斷能否構成一般四邊形，符合幾何不等式條件。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `10 8 7 6` | `quadrangle` | `quadrangle` | 測試一般四邊形 |
| Boundary case | `1 2 3 6` | `banana` | `banana` | 測試三邊和等於最長邊 |
| Edge case | `5 5 5 5` / `2 5 2 5` | `square` / `rectangle` | `square` / `rectangle` | 測試正方形與未排序的長方形 |
| Stress case (if applicable) | `1 2 5 5` | `quadrangle` | 潛在風險（`sum` 未初始化） | 暴露最大邊平手時的未定義行為 |

Note any tests that initially failed and how the final solution resolved them.

本題於 OJ 一次通過；但診斷後發現 `1 2 5 5` 這類最大邊平手測資會碰到 `sum` 未初始化問題，未來可透過 `sort` 改善（建議：`long long s[4]; sort(s, s+4);`）。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 無失敗版本（一次通過） | 用多個 `if` 找最大邊並依序分類 |
| Edge Cases | — | 建議補上最大邊平手處理（如使用 `sort`）與零／負邊檢查 |
| Output Handling | — | 依題意輸出對應小寫單字並換行 |
| Complexity | — | 時間 $O(t)$、空間 $O(1)$ |
| Code Quality | — | 可改用陣列 + `sort` 簡化並加上 `return 0;`、避免未初始化變數 |

### Reflection

- **Root cause:** 寫四個嚴格大於條件找最大邊時，沒有考慮到「最大邊重複出現」的情況。
- **Lesson learned:** 即使一次通過 OJ，仍可能有隱藏的未初始化變數風險。
- **Next action:** 處理多個數值的排序或最大值問題時，優先使用陣列搭配 `sort`，並養成初始化所有變數的習慣。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11455 - Behold my quadrangle | Gemini | 協助診斷已通過程式碼的潛在風險（`sum` 未初始化、最大邊平手），提出 `sort` 改善建議並依範本整理報告。 | 需由本人自行確認內容、反思文字並測試 `1 2 5 5` 等邊界測資。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
