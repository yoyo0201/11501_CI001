# Code Review Report:UVa 11364 - Optimal Parking

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 11364
- **Problem Title:** Optimal Parking
- **Problem Link:** http://140.138.144.29/public/upload/d8228a7cc8.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/UVa11364F.cpp](./src/UVa11364F.cpp)
- **Source Code (Final/Accepted):** [src/UVa11364A.cpp](./src/UVa11364A.cpp)
- **Review Date:** 2026/12/24

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

輸入測資組數 `tc`，每組給商店數量 `n` 與商店在街道上的位置（0～99），計算走訪所有商店再回到車子的最短來回距離。

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

不管車子停在最左商店 `min` 與最右商店 `max` 之間的哪個位置，要走到所有商店再回原點的總距離一定是 `2 * (max - min)`，所以只要找出每組的最大值與最小值即可。

- What difficulty, risk, or ambiguity did you notice at the beginning?

忘記在每組測資開始前重設 `max` 與 `min`，導致上一組測資的最大、最小值殘留影響下一組。

- Why was the initial idea insufficient or inefficient?

數學結論正確，但多組測資未重置狀態會造成第 2 組之後答案錯誤（Wrong Answer）。

### Final Strategy

- What method did you finally use?

在外層 `for(i=1; i<=tc; i++)` 迴圈一開始重新設定 `max = 0;` 與 `min = 1000;`，讀入所有位置更新後輸出 `(max - min) * 2`。

- Why does this method work?

每組測資都在乾淨的初始狀態下獨立求極值，且題目保證位置範圍為 `0 <= x <= 99`，因此 `max = 0, min = 1000` 一定會被正確覆蓋。

- What edge cases did you consider?

只有 1 間商店（`max == min`，距離為 0）、所有商店都在同一位置、位置為 `0` 或 `99`、前一組範圍大於後一組範圍。

### Complexity Analysis

- **Time Complexity:** $O(\sum n)$，每間商店只檢查一次。
- **Space Complexity:** $O(1)$，只維護 `max`、`min` 等常數個變數。
- Explain why these bounds satisfy the problem constraints.
線性掃描不需排序或儲存陣列，時間與空間皆最佳。

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 讀取測資組數 tc
2. 對 i = 1 到 tc：
3.   max = 0, min = 1000
4.   讀取商店數量 n
5.   對 j = 1 到 n：
6.     讀取位置 temp
7.     若 temp >= max，則 max = temp
8.     若 temp <= min，則 min = temp
9.   輸出 (max - min) * 2 並換行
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
  int tc,n,i,j,max=0,min=1000,temp,a;
  cin>>tc;
  for(i=1;i<=tc;i++){
  	cin>>n;
    for(j=1;j<=n;j++){
      cin>>temp;
      if(temp>max)
        max=temp;
      if(temp<min)
        min=temp;
    }
    a=max-min;
    a=a*2;
    cout<<a<<endl;
  }
  
  return 0;
}
```

**Why it failed:**

`max` 與 `min` 只在程式開頭初始化一次，沒有在每組測資前歸零／重設。例如第 1 組範圍是 `[13, 89]`、第 2 組是 `[20, 30]`，第 2 組仍會沿用 `min=13, max=89`，錯誤輸出 `152` 而非 `20`。

### Correct Code

```cpp
#include <iostream>
using namespace std;

int main(){
  int tc,n,i,j,max=0,min=1000,temp,a;
  cin>>tc;
  for(i=1;i<=tc;i++){
    max=0;
    min=1000;
  	cin>>n;
    for(j=1;j<=n;j++){
      cin>>temp;
      if(temp>=max)
        max=temp;
      if(temp<=min)
        min=temp;
    }
    a=max-min;
    a=a*2;
    cout<<a<<endl;
  }
  
  return 0;
}
```

**Why it works:**

在每組測資開始時重置 `max = 0` 與 `min = 1000`，確保上一組的資料完全不會污染下一組。

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 2 組：`4 / 24 13 89 37`、`6 / 7 30 41 14 39 42` | `152`、`70` | `152`、`70` | 測試題目範例與多組測資重置 |
| Boundary case | `1 / 50` | `0` | `0` | 測試只有 1 間商店 |
| Edge case | `2 / 0 99` | `198` | `198` | 測試最遠兩端點 |
| Stress case (if applicable) | 第 1 組 `0 99`、第 2 組 `20 20` | `198`、`0` | `198`、`0` | 確認前組極值不影響後組 |

Note any tests that initially failed and how the final solution resolved them.

初版在第 2 組（`7 30 41 14 39 42`）會受到第 1 組 `max=89` 影響而輸出 `164` 而非 `70`；重置 `max, min` 後修正。

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 缺少每組重置 `max, min` | 每組開始前重新設定 `max=0, min=1000` |
| Edge Cases | 第二組以後受前組極值污染 | 每組皆獨立計算正確 |
| Output Handling | 距離計算公式相同 | 距離計算公式相同 |
| Complexity | 時間 $O(\sum n)$、空間 $O(1)$ | 時間 $O(\sum n)$、空間 $O(1)$ |
| Code Quality | 變數宣告在最外層容易忘記重置 | 正確；建議直接將 `mn, mx` 宣告在測資迴圈內並用第一筆值或 `INT_MAX`/`INT_MIN` 初始化 |

### Reflection

- **Root cause:** 多組測資時把變數宣告在迴圈外，每次迴圈都沒有初始化。
- **Lesson learned:** 把變數宣告在每組測資的迴圈裡面，就不會沒有重置。
- **Next action:** 寫多組測資題目時，將變數宣告在測資迴圈內部。

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 11364 - Optimal Parking | Gemini | 協助比對兩版差異、找出多組測資未重置的典型錯誤，並依範本整理報告。 | 需由本人自行確認內容、反思文字並核對測試案例。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
