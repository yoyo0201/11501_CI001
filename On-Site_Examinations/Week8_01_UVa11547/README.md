# Code Review Report:UVa 11547 - Automatic Answer

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11547
- **Problem Title:** Automatic Answer
- **Problem Link:** http://140.138.144.29/public/upload/372ccdefc7.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11547F.cpp](./src/UVa11547F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11547A.cpp](./src/UVa11547A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `n`，每組給一個整數 `a`，依序進行 `×567 ÷9 +7492 ×235 ÷47 -498` 運算後，輸出結果的十位數字。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用 `long long` 照著題目步驟依序做乘除加減，最後用 `% 100` 再 `/ 10` 取出十位數字。

- What difficulty, risk, or ambiguity did you notice at the beginning?

當算式結果為負數時（例如 `a = -237`），C++ 的 `% 100` 會保留負號，導致 `(-37693) % 100 / 10` 得到 **`-9`** 而非題目要求的 **`9`**。

- Why was the initial idea insufficient or inefficient?

公式等價於 `315 * a + 36962`，在 `a <= -118` 時結果會變成負數；初版沒有先轉正或取絕對值，因此會印出負的十位數，造成 Wrong Answer。

### Final Strategy

- What method did you finally use?

在算式完成後、取十位數前加上 `if (a < 0) a = a * -1;`，再執行 `a = a % 100; b = a / 10;` 並輸出 `b`。

- Why does this method work?

題目要求的是「十位數字（tens column digit）」，必須是 `0` 到 `9` 的非負數字。先將負數轉正後，不論原結果正負，都能透過 `% 100 / 10` 取得正確且非負的十位數字。

- What edge cases did you consider?

負數使最終結果為負（例如 `a = -237`、`a = -1000`）、結果接近 0（如 `a = -117` 得到 `107`，十位數為 `0`）、正數一般測資（如 `a = 637`）。

### Complexity Analysis

- **Time Complexity:** $O(n)$，每筆測資常數次算術運算。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
題目測資範圍 $-1000 \le a \le 1000$，使用 `long long` 不會溢位，時間與空間皆極小。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 n
2. 重複 n 次：
3.   讀取整數 a
4.   a = (((a * 567 / 9) + 7492) * 235 / 47) - 498
5.   若 a < 0，則 a = a * -1
6.   a = a % 100
7.   b = a / 10
8.   輸出 b 並換行
9. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int n;
  cin>>n;
  while(n--){
    long long a,b;
    cin>>a;
    a=a*567;
    a=a/9;
    a=a+7492;
    a=a*235;
    a=a/47;
    a=a-498;
    a=a%100;
    b=a/10;
    cout<<b<<endl;
    
  }
  return 0;  
}
```

**Why it failed:**

未處理負數結果。例如當輸入 `a = -237` 時，計算後 `a = -37693`，在 C++ 中 `-37693 % 100 == -93`、`-93 / 10 == -9`，輸出負號 `-9` 而不是 `9`。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int n;
  cin>>n;
  while(n--){
    long long a,b;
    cin>>a;
    a=a*567;
    a=a/9;
    a=a+7492;
    a=a*235;
    a=a/47;
    a=a-498;
    if(a<0)
      a=a*-1;
    a=a%100;
    b=a/10;
    cout<<b<<endl;
    
  }
  return 0;  
}
```

**Why it works:**

在執行 `% 100` 與 `/ 10` 之前加入 `if (a < 0) a = a * -1;`，將負數結果轉為正數，確保輸入 `-237` 時由 `37693` 正確算出十位數字 `9`，同時也不影響原本正數與 `0` 的計算結果。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `637` | `1` | `1` | 測試題目正數範例（結果 `237617`） |
| Boundary case | `-117` | `0` | `0` | 測試結果接近 0（`107`） |
| Edge case | `-237` | `9` | `9` | 測試負數結果（`-37693`，初版輸出 `-9`） |
| Stress case (if applicable) | `-1000` | `3` | `3` | 測試題目最小負整數邊界（`-278038`） |

Note any tests that initially failed and how the final solution resolved them.

初版在 `a = -237`（結果 `-37693`）與 `a = -1000`（結果 `-278038`）時會分別輸出 `-9` 與 `-3`；補上 `if (a < 0) a = a * -1;` 後即可正確輸出 `9` 與 `3`。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 直接執行 `a % 100 / 10` | 先判斷 `if (a < 0) a = a * -1;` 再執行 `a % 100 / 10` |
| Edge Cases | 負數結果會輸出負的十位數 | 正確處理負數結果 |
| Output Handling | 可能輸出 `-9`～`-1` | 保證輸出非負十位數字 `0`～`9` |
| Complexity | 時間 $O(n)$、空間 $O(1)$ | 時間 $O(n)$、空間 $O(1)$ |
| Code Quality | 缺少負號處理 | 邏輯正確且清楚（亦可使用 `abs()` 簡寫） |

### Reflection

- **Root cause:** 沒注意到可能會有負數。
- **Lesson learned:** 遇到可能為負數的運算結果時要先取絕對值。
- **Next action:** 處理算術題目時，注意題目的計算過程及輸出是否會有負數。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11547 - Automatic Answer | Gemini | 協助比對 `UVa11547F.cpp` 與 `UVa11547A.cpp` 的負號處理差異、更新測試表與報告內容。 | 已自行修正並提供通過版本程式碼；請再次確認反思文字並於本機核對負數測資結果。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
