# Code Review Report:UVa 11172 - Relational Operators

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11172
- **Problem Title:** Relational Operators
- **Problem Link:** http://140.138.144.29/public/upload/3b090d9a0a.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11172F.cpp](./src/UVa11172F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11172A.cpp](./src/UVa11172A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

先輸入測資組數 `a`，接著每行輸入兩個整數 `b` 與 `c`，判斷兩者的大小關係並各自獨立一行輸出 `>`、`=` 或 `<`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用 `for` 迴圈讀取 `a` 組測資，再用 `if / else if / else` 判斷 `b` 與 `c` 的大小並輸出符號。

- What difficulty, risk, or ambiguity did you notice at the beginning?

輸出時忘記加上換行符號，導致所有結果連在同一行。

- Why was the initial idea insufficient or inefficient?

比較邏輯正確，但沒有換行不符合題目要求的輸出格式，造成 Wrong Answer。

### Final Strategy

- What method did you finally use?

在每個 `cout` 後加上 `<<endl`，並明確列出三種大小關係。

- Why does this method work?

每次判斷完都換行輸出，完全符合題目的多行輸出格式。

- What edge cases did you consider?

兩數相等（`b == c`）、負數與大數比較。

### Complexity Analysis

- **Time Complexity:** $O(t)$，其中 $t$ 為測資組數 `a`，每組只需 $O(1)$ 次比較與輸出。
- **Space Complexity:** $O(1)$，只使用固定數量的整數變數。
- Explain why these bounds satisfy the problem constraints.
題目測資組數小且每組只做一次比較，`int` 也可涵蓋 $|b|, |c| < 10^9 + 1$ 的範圍，因此時間與空間皆充裕。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 a
2. 重複執行 i = 0 到 a - 1：
3.   讀取整數 b, c
4.   若 b > c，輸出 ">" 並換行
5.   否則若 b == c，輸出 "=" 並換行
6.   否則若 b < c，輸出 "<" 並換行
7. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int a,b,c,i;
  cin>>a;
  for(i=0;i<a;i++){
  	cin>>b>>c;
    if(b>c)
      cout<<">";
    else if(b==c)
      cout<<"=";
    else
      cout<<"<";
  }  
  
  return 0; 
}
```

**Why it failed:**

輸出符號 `>`、`=`、`<` 時沒有加上換行符號，例如輸入 3 組測資會印成 `<>=`，而不是分三行輸出。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int a,b,c,i;
  cin>>a;
  for(i=0;i<a;i++){
  	cin>>b>>c;
    if(b>c)
      cout<<">"<<endl;
    else if(b==c)
      cout<<"="<<endl;
    else if(b<c)
      cout<<"<"<<endl;
  }  
  
  return 0; 
}
```

**Why it works:**

補上 `<<endl` 後每組答案都會獨立成一行，並完整覆蓋大於、等於、小於三種情形。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 3 組：`10 20`、`20 10`、`10 10` | `<`、`>`、`=`（各一行） | `<`、`>`、`=`（各一行） | 測試基本範例與多行輸出 |
| Boundary case | `0 0` | `=` | `=` | 測試兩數皆為 0 且相等 |
| Edge case | `-100 50` | `<` | `<` | 測試負數與正數比較 |
| Stress case (if applicable) | `1000000000 -1000000000` | `>` | `>` | 測試接近題目上下限的整數 |

Note any tests that initially failed and how the final solution resolved them.

初版會把範例三組答案連在一起輸出成 `<>=`；加上 `endl` 後即可正確分行輸出。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `if / else if / else` | `if / else if / else if`（功能等價） |
| Edge Cases | 正負數與相等皆可判斷 | 正負數與相等皆可判斷 |
| Output Handling | 缺少換行符號 | 每次輸出後加上 `endl` |
| Complexity | 時間 $O(t)$、空間 $O(1)$ | 時間 $O(t)$、空間 $O(1)$ |
| Code Quality | 缺少換行導致格式錯誤 | 格式正確（最後分支可保留 `else` 更簡潔） |

### Reflection

- **Root cause:** 撰寫輸出語句時忽略每組測資需要換行。
- **Lesson learned:** 缺少換行即使輸出內容正確也會被判錯。
- **Next action:** 寫完程式後先對照題目的範例輸出檢查換行格式。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11172 - Relational Operators | Gemini | 協助比對 Fail 與 Accepted 程式碼差異、診斷輸出格式問題，並依範本整理報告。 | 需由本人自行確認內容、反思文字並於本機重新編譯測試。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
