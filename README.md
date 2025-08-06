# Smart Discount Allocation Engine

## 💡 Objective
Distribute a fixed discount kitty fairly among sales agents based on:
- Performance
- Seniority
- Target Achievement
- Active Clients

## 🧠 Logic
- Normalize input scores
- Apply weights: Performance (35%), Target (25%), Seniority (20%), Clients (20%)
- Calculate weighted scores
- Distribute kitty proportionally
- Generate justifications

## 🛠 How to Run (C++)
```
g++ main.cpp -o allocator
./allocator
```

## 🧪 Test Scenarios
1. Normal Case
2. All agents same
3. Rounding edge case

## 📁 Files
- main.cpp
- sample_input.json
- sample_output.json
- test_cases.txt
- README.md