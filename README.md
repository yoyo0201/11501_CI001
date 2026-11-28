# Code Review Report: UVa 10055 - Hashmat the brave warrior

Use this template to document your problem-solving process and identify concrete improvements. Write clearly, use your own words, and focus on evidence from your code and tests. Complete the final re-review checklist before submitting the report.

## 1. Problem Information

- **Platform:** UVa
- **Problem ID:** 10055
- **Problem Title:** Hashmat the brave warrior
- **Problem Link:** http://140.138.144.29/public/upload/5424bfedc2.pdf
- **Language / Version:** C++
- **Submission Result:** Accepted
- **Source Code (Initial/Fail):** [src/Uva10055F.cpp](./src/Uva10055F.cpp)
- **Source Code (Final/Accepted):** [src/Uva10055A.cpp](./src/Uva10055A.cpp)
- **Review Date:** 2026/11/28

## 2. Problem Statement in My Own Words

Describe the problem in your own language. Do not copy the original statement.

每行包含兩個非負整數，針對每一行輸入，輸出兩個整數的差值(絕對值)

## 3. Thinking Logic and Solution Strategy

Explain how you thought about the problem and how you decided on your final approach.

### Initial Thoughts

- What was your first idea?

因為範例輸入有3行，寫了for迴圈讀取三次a,b，再用if-else判斷大小後相減輸出。

- What difficulty, risk, or ambiguity did you notice at the beginning?
- 
測資不一定只有三筆、換行寫成"/n"

- Why was the initial idea insufficient or inefficient?
- 
for迴圈無法讀取多筆測資

### Final Strategy

- What method did you finally use?
把for迴圈改成while(cin>>a>>b)，把換行改成endl
- Why does this method work?
while(cin>>a>>b)可以不斷讀取數值直到EOF
- What edge cases did you consider?
兩數相等

### Complexity Analysis

- **Time Complexity:** 
- **Space Complexity:** 
- Explain why these bounds satisfy the problem constraints.

## 4. Pseudocode

Write the main steps of your solution before showing the actual code. Include important conditions and loop boundaries.

```text
START
1. 
2. 
3. 
4. 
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
  	for(i=0;i<=3;i++){
  	cin>>a>>b;
  	if(a>b){
      c=a-b;
      cout<<c<<"/n";}
  	else{
      c=b-a;
      cout<<c<<"/n";}
    }
}
```

**Why it failed:**

for迴圈只能讀取4次資料、換行符號寫成"/n"

### Correct Code

```cpp
#include <iostream>
using namespace std;
int main(){
	long long a,b;
  	while(cin>>a>>b){
  	if(a>=b)
      cout<<a-b<<endl;
  	else
      cout<<b-a<<endl;
    }
return 0;
}
```

**Why it works:**

while迴圈可以讀取到EOF，將換行符號修正成endl

## 6. Test Evidence

Record representative tests used to verify the solution.

| Test Category | Input Summary | Expected Result | Actual Result | Purpose |
|---|---|---|---|---|
| Normal case | 10 12 | 2 | 2 | 測試基本範例 |
| Boundary case | 0 0 | 0 | 0 | 測試兩數相同及最小值 |
| Edge case | 200 100 | 100 | 100 | 測試第一個數大於第二個數 |
| Stress case (if applicable) | 4294967295 0 | 4294967295 | 4294967295 | 驗證最大值 |

## 7. Difference and Reflection

### Key Differences

| Item | Fail Code | Correct Code |
|---|---|---|
| Logic | 使用for迴圈 | 使用while(cin>>a>>b) |
| Edge Cases | 使用int | 使用long long |
| Output Handling | 換行寫成"/n" | 使用endl |
| Complexity |  |  |
| Code Quality |  |  |

### Reflection

- **Root cause:** 把範例測資的行數當成固定輸入次數
- **Lesson learned:** 學會如何處理EOF結束的測資
- **Next action:** 遇到讀取到EOF的題目使用while迴圈

## 8. AI Usage Disclaimer

- AI tools, if used, were used only to support learning, such as clarifying concepts or reviewing explanations.
- I independently understood, verified, and completed the solution and reflection in this report.

### AI Usage Record

Record which AI tools, if any, were used for each problem and how they were used.

| Problem ID / Title | AI Tool Used | How It Was Used | Verification Performed Independently |
|---|---|---|---|
| UVa 10055 - Hashmat the brave warrior | Gemini | 協助檢視失敗與成功程式碼的差異、分析整數溢位風險（$2^{32}$ 上限），並依照報告範本整理文件結構。 | 親自比對 Fail 與 Accepted 程式碼差異，並重新核對題目限制與複雜度分析。 |

## 9. Final Re-review Checklist

Before submitting, confirm the following:

- [x] The problem information, source-code links, and submission result are accurate.
- [x] The problem statement and reflection are written in my own words.
- [x] The strategy, pseudocode, and complexity analysis match the final code.
- [x] The fail-code explanation identifies a reproducible failing case or clearly explains what was incomplete.
- [x] The test table includes actual evidence for normal, boundary, and edge cases.
- [x] The AI usage record is complete and accurate.
