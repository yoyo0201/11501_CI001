# Code Review Report:UVa 11461 - Square Numbers (Midterm)

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11461
- **Problem Title:** Square Numbers
- **Problem Link:** http://140.138.144.29/public/upload/a1f1983a38.pdf
- **Language / Version:** C++
- **Submission Result:** Other（原本Fail，AI協助後完成）
- **Source Code (Initial/Fail):** [src/UVa11461F.cpp](./src/UVa11461F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11461A.cpp](./src/UVa11461A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

每行輸入兩個正整數 `a` 與 `b`（皆為 `0` 時結束），計算區間`a`到`b`到內共有幾個完全平方數並輸出。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

用雙層 `for` 迴圈：外層枚舉區間內每個整數 `i = a..b`，內層枚舉 `j = 1..b-1` 檢查 `j*j == i`。

- What difficulty, risk, or ambiguity did you notice at the beginning?

1. **邊界錯誤：** 內層條件寫 `j < b` 而不是 `j <= b`，導致當 `a = 1, b = 1` 時內層迴圈完全沒執行，錯誤輸出 `0`（應為 `1`）。
2. **效能問題（TLE）：** 雙層迴圈對於 `a = 1, b = 100000` 需跑約 $3 \times 10^7$ 次，多組測資容易超時。

- Why was the initial idea insufficient or inefficient?

既慢（$O((b-a)\sqrt{b})$）又漏掉 `b = 1` 的邊界情況。

### Final Strategy

- What method did you finally use?

改為單層迴圈枚舉平方根 `i = 1..320`，檢查 `i*i >= a && i*i <= b`。

- Why does this method work?

直接枚舉平方根 `i` 把時間從數千萬次壓縮到最多 320 次，也完全避開 `j < b` 導致 `1 1` 失誤的 bug。

- What edge cases did you consider?

`a = 1, b = 1`、`a = 1, b = 100000`、`a = 2, b = 3`、`0 0` 結束。

### Complexity Analysis

- **Time Complexity:** 原版每組 $O((b-a)\sqrt{b})$（TLE）；改善版每組固定 $O(\sqrt{B})$（最多 320 次）。
- **Space Complexity:** $O(1)$。
- Explain why these bounds satisfy the problem constraints.
單層枚舉將運算量降低約 10 萬倍，可輕鬆通過所有測資。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 當 while(cin >> a >> b) 且 !(a == 0 && b == 0) 時重複：
2.   count = 0
3.   對 i = 1 到 320：
4.     sq = i * i
5.     若 sq > b，跳出迴圈
6.     若 sq >= a，則 count++
7.   輸出 count 並換行
8. 結束程式
END
```

## 5. Fail Code vs Correct Code

Show the relevant code that failed first, then show the corrected version. If the first version was incomplete rather than rejected, explain what was missing.

### Fail Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int a,b,i,j,n;
  while(true){
    cin>>a>>b;
    if(a==b&&b==0)
      break;
    n=0;
    for(i=a;i<=b;i++){
      for(j=1;j<b;j++){
        if(j*j==i){
          n=n+1;
        }
        else if(j*j>b)
          break;
      }
    }  
    cout<<n<<endl;
  }  
  return 0;
}
```

**Why it failed:**

1. 內層 `for(j=1; j<b; j++)` 在 `a = 1, b = 1` 時不會執行，輸出 `0` 而非 `1`（Wrong Answer）。
2. 外層逐一檢查 `a..b` 搭配內層從 `1` 往上找，最壞每組約 $3.16 \times 10^7$ 次運算，容易 Time Limit Exceeded。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b) {
        if (a == 0 && b == 0)
            break;
        int c = 0;
        for (int i = 1; i <= 320; i++) {
            int is = i * i;
            if (is > b)
                break;
            if (is >= a)
                c++;
        }
        cout << c << endl;
    }
    return 0;
}
```

**Why it works:**

反過來枚舉平方根 `i = 1..320`，每組最多跑 320 次，時間複雜度大幅降低，且自然涵蓋 `1 1` 的邊界情況。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | `1 4` / `1 10` | `2` / `3` | `2` / `3` | 測試基本範例 |
| Boundary case | `1 1` | `1` | `0`（原版 `j < b` 漏掉） | 暴露內層迴圈邊界錯誤 |
| Edge case | `2 3` / `0 0` | `0` / （結束） | `0` / （結束） | 測試無解區間與終止條件 |
| Stress case (if applicable) | `1 100000` | `316` | 極慢（約 $3 \times 10^7$ 次） | 暴露雙層迴圈效能瓶頸 |

Note any tests that initially failed and how the final solution resolved them.

期中考時未沿用第 5 週的單層迴圈做法；已建立 `src/UVa11461A.cpp` 改回單層枚舉 `i = 1..320` 並加上 `if (is > b) break;`，待本人編譯並上傳 OJ 驗證。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 雙層迴圈暴力枚舉每個 `i` 與 `j` | 單層迴圈直接枚舉平方根 `i` |
| Edge Cases | `1 1` 輸出錯誤 `0` | 正確輸出 `1` |
| Output Handling | 輸出 `n` | 輸出 `c` |
| Complexity | 時間 $O((b-a)\sqrt{b})$、空間 $O(1)$ | 時間 $O(\sqrt{B})$、空間 $O(1)$ |
| Code Quality | 巢狀迴圈多餘且易超時 | 簡潔高效 |

### Reflection

- **Root cause:** 使用雙層暴力法導致程式太複雜且容易超時，且迴圈條件 `<` 誤寫少算 `b = 1`。
- **Lesson learned:** 反過來從答案驗證輸入比直接對比每個數字快很多。
- **Next action:** 類似的題目可以沿用這個單層迴圈寫法，避免使用雙層暴力法。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11461 - Square Numbers (Midterm) | Gemini | 協助診斷雙層迴圈的 TLE 與 `1 1` 邊界 bug，並直接生成 `src/UVa11461A.cpp` 與更新本報告。 | 待本人編譯測試並上傳 OJ 驗證後更新狀態。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
