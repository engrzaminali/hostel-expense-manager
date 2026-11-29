Hostel Expense Manager

Problem Description
Hostel students often struggle to track their monthly pocket money across daily meals, books, and personal expenses, leading to overspending before the month ends. Hostel Expense Manager is a console-based C++ application designed to help students record expenses, monitor remaining savings, receive budget alerts, and make informed saving decisions.

Features
- Add Expense: Records expense names and amounts with input validation (cin.fail() and alphabetic checks).
- View All Expenses: Displays all recorded expenses in a numbered list.
- Total, Savings & High/Low Analysis: Calculates total spending, remaining savings, triggers an 80% budget alert or overspending warning, and identifies the highest and lowest expenses.
- Investment Suggestion: Recommends practical student saving options based on remaining balance.
- Delete One Expense: Removes a specific expense by item number and shifts remaining array elements left.
- Clear All Expenses: Resets the expense counter to zero.
- Final Summary: Prints a complete financial summary upon exiting.

How to Compile and Run
g++ main.cpp -o hostel-expense-manager
./hostel-expense-manager

Sample Usage
Screenshots of the program running with valid, boundary, and invalid inputs are available in the screenshots/ folder.

Test Cases
Full documentation of all five test cases (normal, boundary, invalid, feature-specific, and edge cases) is available in tests/test-cases.md.

Author
Name: Zamin Ali Sumro
Department: Computer Systems Engineering (CSE-1), Sukkur IBA University
Course: CSE-122: Computer Programming (Lab 14 Open-Ended Project)
