# Code Review Report:UVa 11332 - Summing Digits

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11332
- **Problem Title:** Summing Digits
- **Problem Link:** http://140.138.144.29/public/upload/632fa4e96d.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11332F.cpp](./src/UVa11332F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11332A.cpp](./src/UVa11332A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取正整數 `a`，若為 `0` 就結束。不斷把每個數字的個位數相加，只剩下個位數後輸出結果。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用 `while(a>=10)` 配合 `sum += a % 10` 把每一位數加起來。

- What difficulty, risk, or ambiguity did you notice at the beginning?

忘記在迴圈中把 `a` 除以 `10`，導致 `a` 永遠沒有變小而陷入無窮迴圈（Time Limit Exceeded），且如果一次加總後還是大於等於 10，沒有重複再加。

- Why was the initial idea insufficient or inefficient?

`while(a>=10)` 裡沒有更新 `a`，程式無法結束；且輸入可能很大（最高到 $2 \times 10^9$），使用 `long long` 更保險。

### Final Strategy

- What method did you finally use?

改用 `while(cin>>a)` 讀取並判斷 `a==0` 結束，在 `while(a>=10)` 中直接執行 `a = (a/10) + (a%10);`。

- Why does this method work?

每次將 `a` 替換成 `(a/10) + (a%10)` 時，`a` 的數值會嚴格遞減，且對 `9` 取餘數不變（數位根性質），因此當 `a < 10` 時結果一定等於反覆相加所有位數後的個位數。

- What edge cases did you consider?

輸入本來就是個位數（如 `2`）、大數（如 `1234567892`）、結束條件 `0`。

### Complexity Analysis

- **Time Complexity:** 每筆測資最壞 $O(d)$（或更精確為反覆減小至個位數的步數，在題目上限內通常很少；若單純取各位數相加為 $O(\log_{10} a)$），注意若用 `a=(a/10)+(a%10)` 其實對超大數可能做較多次（例如 `1234567892` 需多次減 9），改用完整拆位累加為 $O(\log_{10} a)$ 更穩定。
- **Space Complexity:** $O(1)$，只使用固定變數。
- Explain why these bounds satisfy the problem constraints.
題目上限為 $2 \times 10^9$，此題測資組數不大，`long long` 可避免溢位，整體仍在時限內完成。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a) 讀入整數時重複執行：
2.   若 a == 0，跳出迴圈
3.   當 a >= 10 時重複：
4.     a = (a / 10) + (a % 10)
5.   輸出 a 並換行
6. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;
main(){
  int a,i,sum=0;
  while(true){
    sum=0;
    cin>>a;
    if(a==0)
      break;
    while(a>=10){
      sum+=a%10;
      
     
    }
  	cout<<sum<<endl;
  }
  
  
 return 0; 
}
```

**Why it failed:**

`while(a>=10)` 迴圈內只有 `sum += a % 10;` 而沒有執行 `a /= 10;`，只要輸入 `a >= 10` 就會陷入無窮迴圈（TLE）。此外，即使 `a < 10`，`sum` 仍是 `0`，會輸出錯誤答案 `0`。

### Correct Code

```cpp
#include <iostream>
using namespace std;
main(){
  long long a,i,sum=0,b;
  while(cin>>a){
    if(a==0)
      break;
    while(a>=10){
    	a=(a/10)+(a%10); 
    }
     
  	cout<<a<<endl;
  }
  
  
 return 0; 
}
```

**Why it works:**

每次執行 `a = (a/10) + (a%10);` 等價於把個位數拆出並加到剩餘高位數上，一方面保證 `a` 嚴格變小不會無窮迴圈，另一方面維持數位根不變，最後 `a < 10` 時直接輸出 `a`（個位數也能直接正確輸出）。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `11` / `47` | `2` / `2` | `2` / `2` | 測試基本多次數位相加 |
| Boundary case | `2` | `2` | `2` | 測試原本就是個位數 |
| Edge case | `0` | （結束不輸出） | （結束不輸出） | 測試終止條件 |
| Stress case (if applicable) | `1234567892` | `2` | `2` | 測試題目給定的大整數範例 |

Note any tests that initially failed and how the final solution resolved them.

初版在輸入 `11` 時會無窮迴圈、輸入 `2` 時會輸出 `0`；修正後皆可正確輸出 `2`。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | `while(a>=10)` 缺少更新 `a` | 使用 `a = (a/10) + (a%10)` 持續收斂 |
| Edge Cases | `int` 且個位數會輸出 `0` | `long long` 且直接輸出 `a` |
| Output Handling | 輸出未正確計算的 `sum` | 輸出收斂後的 `a` |
| Complexity | 無窮迴圈（TLE） | 空間 $O(1)$（建議補充數學式 $O(1)$：`1 + (a-1)%9`） |
| Code Quality | 缺少 `int` 回傳型別、有多餘變數 `i` | 仍有 `main()` 省略 `int` 及未使用變數 `i, sum, b` |

### Reflection

- **Root cause:** 寫 `while` 迴圈時忘記更新控制變數 `a`，也沒有處理重複加總。
- **Lesson learned:** 每個 `while` 迴圈都必須檢查條件變數是否會結束。
- **Next action:** 養成寫 `int main()`的習慣、刪除未使用變數。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11332 - Summing Digits | Gemini | 協助分析無窮迴圈原因、解釋 `a=(a/10)+(a%10)` 的數位根不變性，並提醒補上 `int main()` 與清理未使用變數。 | 需由本人自行確認內容、反思文字並於本機編譯測試。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
