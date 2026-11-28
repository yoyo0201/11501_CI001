# Code Review Report:UVa 10071 - Back to High School Physics

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10071
- **Problem Title:** Back to High School Physics
- **Problem Link:** http://140.138.144.29/public/upload/5424bfedc2.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/Uva10071F.cpp](./src/Uva10071F.cpp)
- **Source Code (Final/Accepted):** [src/Uva10071A.cpp](./src/Uva10071A.cpp)
- **Review Date:** 2026/11/28

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

每行輸入兩個整數v與t，分別代表經過時間t之後的速度v與該時間點，計算在2t內的位移並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

利用等加速度運動公式，2t時間內的位移為2vt，所以直接算v*t*2。

- What difficulty, risk, or ambiguity did you notice at the beginning?

大括號位置放錯導致return 0;寫在main()外面、測資是 EOF 結束。

- Why was the initial idea insufficient or inefficient?

算式本身沒問題，但Uva10071F.cpp因為main()提前結束造成編譯錯誤。

### Final Strategy

- What method did you finally use?

用while(cin>>a>>b)讀取每組輸入，輸出a*b*2。

- Why does this method work?

利用等加速度位移公式，搭配while(cin>>a>>b)持續讀到 EOF。

- What edge cases did you consider?

速度v為負數或0、時間t為0。

### Complexity Analysis

- **Time Complexity:** 每筆測資 $O(1)$，整體為 $O(n)$（$n$ 為輸入行數）。
- **Space Complexity:** $O(1)$，只使用兩個整數變數。
- Explain why these bounds satisfy the problem constraints.
每筆只有常數次運算與輸出，即使有多筆 EOF 測資也能在時間與記憶體限制內完成。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 宣告整數變數 a, b
2. 當 while(cin >> a >> b) 能成功讀取到 EOF 時，重複執行：
3.   計算並輸出 a * b * 2 與換行
4. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int a,b;
  while(cin>>a>>b){
    cout<<a*b*2<<endl;
  }
}
return 0;
```

**Why it failed:**

main()的右大括號}提早關閉，導致return 0;放在函式外面，造成編譯錯誤。

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main(){
  int a,b;
  while(cin>>a>>b){
    cout<<a*b*2<<endl;
  }
return 0;
}
```

**Why it works:**

把 return 0; 放回 main() 函式內部，讓程式能正常編譯，並透過 while(cin>>a>>b) 處理所有測資直到 EOF。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 5 12 | 120 | 120 | 測試基本範例 |
| Boundary case | 0 0 | 0 | 0 | 測試速度與時間皆為 0 |
| Edge case | -5 12 | -120 | -120 | 測試負速度情況 |
| Stress case (if applicable) | 100 200 | 40000 | 40000 | 測試題目給定的最大值範圍 |

Note any tests that initially failed and how the final solution resolved them.

因為 return 0; 寫在 main() 外面無法通過編譯；修正大括號與 return 0; 位置後即可正常執行並通過測資。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 迴圈與計算邏輯相同 | 迴圈與計算邏輯相同 |
| Edge Cases | 負數與零值未特別處理，且無法編譯 | 可正常處理零與負速度 |
| Output Handling | return 0; 在 main() 外導致編譯失敗 | 正常輸出並結束程式 |
| Complexity | 無法通過編譯 | 時間 $O(n)$、空間 $O(1)$ |
| Code Quality | 大括號與 return 位置錯誤 | 結構完整可正常編譯 |

### Reflection

- **Root cause:** return 0;寫在main()外面，導致編譯失敗。
- **Lesson learned:** 就算算式與迴圈寫對，語法錯誤還是會導致失敗。
- **Next action:** 送出前確認大括號的位置及語法是否正確。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10071 - Back to High School Physics | Gemini | 協助整理解題思路、公式推導說明，並依照第一份報告風格產出範本內容。 | 親自核對程式碼、公式推導與測試案例結果。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.