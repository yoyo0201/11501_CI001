# Code Review Report:UVa 11388 - GCD LCM

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11388
- **Problem Title:** GCD LCM
- **Problem Link:** http://140.138.144.29/public/upload/a3cecaf75f.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11388F.cpp](./src/UVa11388F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11388A.cpp](./src/UVa11388A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `n`，每組給兩個正整數 `g`（最大公因數）與 `l`（最小公倍數），找一對正整數 `(a, b)` 使得 `gcd(a, b) = g` 且 `lcm(a, b) = l`（且 `a` 盡量小）；若無解則輸出 `-1`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

一開始尚未推導出條件，先寫了固定輸出 `-1` 的測試框架版本。

- What difficulty, risk, or ambiguity did you notice at the beginning?

以為需要暴力枚舉所有可能的正整數對 `(a, b)`。

- Why was the initial idea insufficient or inefficient?

`UVa11388F.cpp` 只是未完成的骨架，對有解的情況（如 `g = 1, l = 2`）一律輸出 `-1`，導致 Wrong Answer。

### Final Strategy

- What method did you finally use?

直接檢查 `l % g == 0`：若成立就輸出 `g l`，否則輸出 `-1`。

- Why does this method work?

根據數論性質，兩數的 GCD 必整除 LCM；反之只要 $g \mid l$，直接取 `(g, l)` 就滿足 $\gcd(g, l) = g$ 且 $\operatorname{lcm}(g, l) = l$，同時 `g` 也是 `a` 最小可能的值。

- What edge cases did you consider?

`g == l`（此時 `l % g == 0`，輸出 `g g`）、`g` 不整除 `l`（無解輸出 `-1`）、`g = 1` 的情況。

### Complexity Analysis

- **Time Complexity:** $O(n)$，每組測資只需 $O(1)$ 次取餘數。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
透過數學觀察將搜尋問題降為常數時間判斷，效率最佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 n
2. 重複執行 i = 0 到 n - 1：
3.   讀取正整數 g, l
4.   若 l % g == 0，輸出 g 與 l（空格分隔）並換行
5.   否則輸出 -1 並換行
6. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int n,a,b,i,g,l;
  cin>>n;
  for(i=0;i<n;i++){
  	cin>>g>>l;
    cout<<"-1"<<endl;
  }
  return 0;
}
```

**Why it failed:**

缺少判斷邏輯，對所有測資一律輸出 `-1`（例如輸入 `1 2` 應輸出 `1 2`，卻輸出 `-1`）。

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int n,a,b,i,g,l,p;
  cin>>n;
  for(i=0;i<n;i++){
  	cin>>g>>l;
    p=l%g;
    if(p==0)
      cout<<g<<" "<<l<<endl;
    else
      cout<<"-1"<<endl;
  }
  return 0;
}
```

**Why it works:**

若 $g \mid l$，取 `(g, l)` 必定同時滿足最大公因數為 `g`、最小公倍數為 `l` 且第一個數最小；若 $g \nmid l$，則不可能存在任何整數對滿足條件。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1 2` | `1 2` | `1 2` | 測試有解基本情況 |
| Boundary case | `5 5` | `5 5` | `5 5` | 測試 `g == l` |
| Edge case | `3 4` | `-1` | `-1` | 測試 `l % g != 0` 無解情況 |
| Stress case (if applicable) | `1 1000000000` | `1 1000000000` | `1 1000000000` | 測試大數（`int` 範圍內） |

Note any tests that initially failed and how the final solution resolved them.

初版輸入 `1 2` 時輸出 `-1`；補上 `l % g == 0` 判斷後即可正確輸出 `1 2`。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 未實作判斷，固定輸出 `-1` | 檢查 `l % g == 0` |
| Edge Cases | 所有有解測資皆錯誤 | 可正確處理有解與無解情況 |
| Output Handling | 一律輸出 `-1` | 有解輸出 `g l`，無解輸出 `-1` |
| Complexity | 時間 $O(n)$、空間 $O(1)$ | 時間 $O(n)$、空間 $O(1)$ |
| Code Quality | 含未使用變數 `a, b` | 邏輯簡潔正確，但仍保留未使用變數 `a, b` |

### Reflection

- **Root cause:** 一開始沒想到 GCD 與 LCM 的整除關係。
- **Lesson learned:** 遇到這類題目先想數學性質（例如 GCD 必整除 LCM）。
- **Next action:** 交卷前清除未使用的變數，並嘗試推導數學性質避免盲目暴力法。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11388 - GCD LCM | Gemini | 協助補充 GCD/LCM 整除性說明、差異對照並依範本整理報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
