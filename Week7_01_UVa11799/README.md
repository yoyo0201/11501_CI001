# Code Review Report:UVa 11799 - Horror Dash

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11799
- **Problem Title:** Horror Dash
- **Problem Link:** http://140.138.144.29/public/upload/cb877c58b3.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11799F.cpp](./src/UVa11799F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11799A.cpp](./src/UVa11799A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `tc`，每組先輸入學生人數 `n`，再輸入 `n` 個正整數速度，找出該組中的最大速度並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用雙層 `for` 迴圈，外層跑測資組數、內層讀入每個學生的速度並持續更新最大值。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. 內層 `for` 迴圈誤用了跟外層相同的變數 `i`，導致外層迴圈計數被破壞。
2. 輸出時寫成 `"Case " << tc`，把總組數當成目前組別編號。

- Why was the initial idea insufficient or inefficient?

巢狀迴圈共用同一個計數變數會導致執行次數錯亂，且 Case 編號完全錯誤，造成 Wrong Answer。

### Final Strategy

- What method did you finally use?

幫內層迴圈新增獨立變數 `j`，並將輸出修正為 `cout << "Case " << i << ": " << a << endl;`。

- Why does this method work?

外層 `i`（1 到 `tc`）與內層 `j`（1 到 `n`）互不干擾，每組開始前將 `a` 重設為 `0`，透過 `b = a; cin >> a; if (b > a) a = b;` 保留目前最大值。

- What edge cases did you consider?

只有 1 個學生（`n = 1`）、所有速度相同、最大值在第一個或最後一個位置。

### Complexity Analysis

- **Time Complexity:** $O(\sum n)$，即所有測資的學生速度總個數。
- **Space Complexity:** $O(1)$，邊讀邊維護最大值，不需存陣列。
- Explain why these bounds satisfy the problem constraints.
線性掃描且只用常數個變數，效率最佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 tc
2. 對 i = 1 到 tc：
3.   a = 0
4.   讀取人數 n
5.   對 j = 1 到 n：
6.     b = a
7.     讀取新速度 a
8.     若 b > a，則 a = b（保留較大值）
9.   輸出 "Case " + i + ": " + a 並換行
10. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int tc,n,i,a=0,b;
  cin>>tc;
  for(i=1;i<=tc;i++){
    a=0;
  	cin>>n;
    for(i=1;i<=n;i++){
      b=a;
      cin>>a;
      if(b>a)
        a=b;
    }
    cout<<"Case "<<tc<<": "<<a<<endl;
  }
  
  return 0;
}
```

**Why it failed:**

1. 內外層 `for` 迴圈共用同一個變數 `i`，內層跑完後 `i = n + 1`，可能直接跳出外層或造成無窮迴圈（當 `n < tc` 時）。
2. 輸出寫成 `Case << tc`，永遠顯示總測資數而非目前第幾組。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int tc,n,i,a=0,b,j;
  cin>>tc;
  for(i=1;i<=tc;i++){
    a=0;
  	cin>>n;
    for(j=1;j<=n;j++){
      b=a;
      cin>>a;
      if(b>a)
        a=b;
    }
    cout<<"Case "<<i<<": "<<a<<endl;
  }
  
  return 0;
}
```

**Why it works:**

外層與內層分別使用 `i` 與 `j`，迴圈計數互不影響；輸出也正確使用外層變數 `i`。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 2 組：`5 9 3 5 2 6`、`1 2` | `Case 1: 9`、`Case 2: 2` | `Case 1: 9`、`Case 2: 2` | 測試基本範例 |
| Boundary case | `1 1` | `Case 1: 1` | `Case 1: 1` | 測試單一元素與最小值 |
| Edge case | `4 10 10 10 10` | `Case 1: 10` | `Case 1: 10` | 測試全部數值相等 |
| Stress case (if applicable) | `1 10000`（含最大速度） | `Case 1: 10000` | `Case 1: 10000` | 測試題目上限速度 |

Note any tests that initially failed and how the final solution resolved them.

初版輸入 `tc=2, n=5` 時會把 `i` 覆蓋為 `6`，導致第 2 組測資完全被跳過，且印出 `Case 2: 9`；改用 `j` 與 `i` 後正常執行。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 內外層共用變數 `i` | 外層 `i`、內層 `j` 分離 |
| Edge Cases | `n >= tc` 會跳過後續測資、`n < tc` 可能無窮迴圈 | 任意 `tc, n` 皆正常執行 |
| Output Handling | 輸出 `Case tc:` | 輸出 `Case i:` |
| Complexity | — | 時間 $O(\sum n)$、空間 $O(1)$ |
| Code Quality | 巢狀迴圈變數衝突 | 正確；另建議用 `mx` 與 `x` 分開存最大值與輸入，比用 `a, b` 互換直覺 |

### Reflection

- **Root cause:** 寫迴圈內的迴圈時不小心複製了外層的變數名稱 `i`，輸出誤寫成總數 `tc`。
- **Lesson learned:** 巢狀迴圈每層一定要使用不同變數名稱，避免外層變數被覆蓋。
- **Next action:** 寫 `for` 迴圈一律採用 `for (int i = ...)` 與 `for (int j = ...)` 的方式。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11799 - Horror Dash | Gemini | 協助比對兩版差異、找出迴圈變數衝突與 Case 編號錯誤，並依範本整理報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
