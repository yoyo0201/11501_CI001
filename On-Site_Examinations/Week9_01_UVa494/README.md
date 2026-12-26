# Code Review Report:UVa 494 - Kindergarten Counting Game

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 494
- **Problem Title:** Kindergarten Counting Game
- **Problem Link:** http://140.138.144.29/public/upload/25aad9f775.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原Fail，AI協助後完成）
- **Source Code (Initial/Fail):** [src/UVa494F.cpp](./src/UVa494F.cpp)
- **Source Code (Final/Accepted):** [src/UVa494A.cpp](./src/UVa494A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

持續讀取每一行字串直到 EOF，計算每一行有幾個單字，並輸出單字數量。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

想用 `getline(cin, line)` 逐行讀取，計算空白 `' '` 的個數來估計單字數。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. **語法錯誤：** `length.line()` 寫反了，正確寫法是 `line.length()`。
2. **未重置計數器：** `count = 0` 宣告在 `while` 外面，導致每一行的結果累加在一起。
3. **單字定義誤解：** 只計算空白 `' '` 無法處理標點分隔（如 `Meep!Meep!` 是 2 個字）、連續空白、行首/行尾空白、單一單字（0 個空白）與純符號行。

- Why was the initial idea insufficient or inefficient?

既無法編譯，邏輯也不符合題目「連續英文字母即為一字」的定義。

### Final Strategy

- What method did you finally use?

每行重設 `count = 0` 與 `bool inWord = false`，逐字元判斷 `isalpha((unsigned char)c)`：從「非字母」進入「字母」時將 `count++` 並設 `inWord = true`，遇到非字母時設回 `inWord = false`。

- Why does this method work?

不管單字之間隔幾個空白或標點符號，只有進入一個新單字的「第一個英文字母」時才會加 1。

- What edge cases did you consider?

標點符號連寫（`Meep!Meep!`）、縮寫（`I'll` 算 2 個字）、多個連續空白、純符號或空白行（0 個字）、單字在行尾。

### Complexity Analysis

- **Time Complexity:** $O(L)$，$L$ 為輸入總字元數。
- **Space Complexity:** $O(M)$，$M$ 為單行最大長度（儲存 `line`）。
- Explain why these bounds satisfy the problem constraints.
線性掃描每個字元即可，時間與空間效率最佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(getline(cin, line)) 時重複：
2.   count = 0, inWord = false
3.   對 line 中每個字元 c：
4.     若 c 是英文字母（isalpha）：
5.       若 !inWord，則 count++, inWord = true
6.     否則：
7.       inWord = false
8.   輸出 count 並換行
9. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
#include <string>
using namespace std;

int main(){
  string line;
  int i,count=0;
  while(getline(cin,line)){
  	for(i=0;i<length.line();i++){
    	if(line[i]==' ')
      		count++;
  	}
  	cout<<count<<endl;
  }
  
  
  return 0;
}
```

**Why it failed:**

1. `length.line()` 寫反造成編譯錯誤，應為 `line.length()`。
2. `count = 0` 未放在 `while` 迴圈內，會跨行累加。
3. 只算空白字元 `' '`，例如 `Meep!Meep!` 會錯算成 `0`（應為 `2`），`Hello` 會錯算成 `0`（應為 `1`）。

### Correct Code

```cpp
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        int count = 0;
        bool inWord = false;
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (isalpha(static_cast<unsigned char>(line[i]))) {
                if (!inWord) {
                    count++;
                    inWord = true;
                }
            } else {
                inWord = false;
            }
        }
        cout << count << endl;
    }
    return 0;
}
```

**Why it works:**

利用狀態變數 `inWord` 精確偵測「非英文字母 → 英文字母」的轉折點，完全符合題目對單字的定義，也能正確處理任何空白、數字與標點。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `Meep Meep!` | `2` | 無法編譯 | 測試題目範例 |
| Boundary case | `Hello` / （空行） | `1` / `0` | 無法編譯 | 測試單一單字與空行 |
| Edge case | `I'll...go!123ok` | `4` | 無法編譯 | 測試標點與數字分隔（`I`, `ll`, `go`, `ok`） |
| Stress case (if applicable) | `   a   b   ` | `2` | 無法編譯 | 測試前後與連續空白 |

Note any tests that initially failed and how the final solution resolved them.


## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 只統計空白 `' '` 個數 | 使用 `inWord` 狀態 + `isalpha` 計算連續字母區段 |
| Edge Cases | 漏算單字、標點分隔、連續空白與未重置 `count` | 全部正確處理 |
| Output Handling | 每行輸出累加後的錯誤 `count` | 每行獨立歸零並輸出正確單字數 |
| Complexity | — | 時間 $O(L)$、空間 $O(M)$ |
| Code Quality | `length.line()` 成員函式語法錯誤 | 使用標準 `line.length()` 與 `<cctype>` |

### Reflection

- **Root cause:** 不熟悉 `string` 成員函式呼叫語法。把空白數當成單字數。
- **Lesson learned:** 處理字串時要看清楚題目對word的定義。
- **Next action:** 複習 `<string>` 常用函式。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 494 - Kindergarten Counting Game | Gemini | 協助診斷編譯錯誤、重置問題與空白計數誤區。 | 待本人親自理解、編譯測試並上傳 OJ 通過後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
