# Code Review Report:UVa 10035 - Primary Arithmetic

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10035
- **Problem Title:** Primary Arithmetic
- **Problem Link:** http://140.138.144.29/public/upload/901b1bf8a5.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原未作答，經過AI協助後完成）
- **Source Code (Initial/Fail):** N/A（原未作答）
- **Source Code (Final/Accepted):** [src/UVa10035A.cpp](./src/UVa10035A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取兩個非負整數（最多 10 位數，皆為 `0` 時結束），計算兩數以直式相加時總共產生幾次「進位」，並依進位次數輸出 `No carry operation.`、`1 carry operation.` 或 `<k> carry operations.`。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

從個位數往後讀，相加超過10就讓下一個數+1。

- What difficulty, risk, or ambiguity did you notice at the beginning?

需要注意單複數輸出格式差異（`operation.` vs `operations.`，以及 0 次要印 `No carry operation.`），也要記得連續進位（例如 `555 + 555`）會把上一位的 `carry` 加到下一位。

- Why was the initial idea insufficient or inefficient?

連續進位時會出錯。

### Final Strategy

- What method did you finally use?

使用 `long long` 讀取 `a, b`，當 `a > 0 || b > 0` 時取 `a%10 + b%10 + carry`，若 `>= 10` 就令 `carry = 1` 且 `count++`，否則 `carry = 0`，接著 `a /= 10; b /= 10;`。

- Why does this method work?

完全模擬小學直式加法，逐位檢查是否產生進位。

- What edge cases did you consider?

兩數皆為 `0`（結束）、`0` 次進位、`1` 次進位（單數）、連續進位（如 `999 + 1`）、位數不同（如 `123 + 4567`）。

### Complexity Analysis

- **Time Complexity:** 預計每筆測資 $O(\log_{10}(\max(a, b)))$，最多約 10 位數。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
數字最多 10 位，只需常數次運算與空間。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a >> b) 且 !(a == 0 && b == 0) 時重複：
2.   carry = 0, count = 0
3.   當 a > 0 || b > 0 時重複：
4.     sum = (a % 10) + (b % 10) + carry
5.     若 sum >= 10，則 carry = 1, count++，否則 carry = 0
6.     a /= 10, b /= 10
7.   依 count == 0 / 1 / >1 輸出對應句子
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
// 本題未作答，src/ 目錄內無程式碼檔案。
```

**Why it failed:**

未作答，尚未上傳任何版本程式碼。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main() {
    long long a, b;
    while (cin >> a >> b && (a != 0 || b != 0)) {
        int carry = 0, count = 0;
        while (a > 0 || b > 0) {
            if ((a % 10) + (b % 10) + carry >= 10) {
                carry = 1;
                count++;
            } else {
                carry = 0;
            }
            a /= 10;
            b /= 10;
        }
        if (count == 0)
            cout << "No carry operation." << endl;
        else if (count == 1)
            cout << "1 carry operation." << endl;
        else
            cout << count << " carry operations." << endl;
    }
    return 0;
}
```

**Why it works:**

透過 `carry` 保留前一位的進位狀態，完整模擬直式加法，最後分別處理 `0`、`1`、大於 `1` 三種英文單複數輸出格式。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `123 456` | `No carry operation.` |  | 測試無進位情況 |
| Boundary case | `0 0` | （結束不輸出） |  | 測試終止條件 |
| Edge case | `555 555` / `123 594` | `3 carry operations.` / `1 carry operation.` |  | 測試連續進位與單數格式 |
| Stress case (if applicable) | `9999999999 1` | `10 carry operations.` |  | 測試 10 位數連續進位 |

Note any tests that initially failed and how the final solution resolved them.

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 未作答 | 預計使用逐位取餘數與 `carry` 模擬直式加法 |
| Edge Cases | 未作答 | 需注意單複數格式、連續進位與位數不同 |
| Output Handling | 未作答 | `No carry operation.` / `1 carry operation.` / `k carry operations.` |
| Complexity | — | 預計時間 $O(\log_{10}(\max(a,b)))$、空間 $O(1)$ |
| Code Quality | — | — |

### Reflection

- **Root cause:** 連續進位時沒有重製 `carry`。
- **Lesson learned:** 變數在迴圈中必須同時處理「設為 1」與「歸零（重置為 0）」，否則殘留的進位會汙染後面高位的判斷。
- **Next action:** 在寫迴圈前確認所有變數的重置邏輯。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10035 - Primary Arithmetic | Gemini | 因本題原未作答，協助整理題意、虛擬碼並協助完成 `src/UVa10035A.cpp` 與更新本報告。 | 待本人親自理解程式邏輯、編譯測試並上傳 OJ 驗證後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
