# Budget Buddy: Personal Expense Tracker

## 1. Project Title and Problem Statement

**Project:** Budget Buddy (Problem 4: Personal Expense Tracker)

**Problem statement:** Build a simple expense tracker in C to help a student manage a monthly budget. The program accepts a monthly budget, records multiple expenses, sorts them into categories, and tells the student how much has been spent, how much is left, and when the budget is at risk.

## 2. Team Details

| Item | Details |
|------|---------|
| Team Name | Byte Squad |
| Batch | 22 |
| Member 1 | Dhruv Sharma (SAP ID: 590032947) |
| Member 2 | Yashika Kathait (SAP ID: 590032718) |
| Member 3 | Ananya Pushkar (SAP ID: 590033797) |

## 3. Objectives and Features

**Objectives**
- Accept a monthly budget and record multiple expenses.
- Categorize every expense (food, travel, books, entertainment and more).
- Calculate total spending and remaining budget.
- Show the highest-spending category and warn when the budget is exceeded.

**Features**
- **Month and year selection:** each month gets its own file (`expenses_<month>_<year>.txt`), so data is saved and reloaded the next time the program runs.
- **7 categories:** Food, Travel, Books, Entertainment, Subscriptions, Mobile and Internet, Others.
- **Add multiple expenses** in one go (up to 100 per month).
- **Expense summary:** every expense listed, category-wise totals, total spent, remaining budget, highest-spending category.
- **Budget status:**
  - `CAUTION` when 80% or more of the budget is used.
  - `WARNING` when the budget is exceeded, with the exact overshoot amount.
- **Careless purchase alert:** a warning appears whenever a single expense is more than 20% of the monthly budget.
- **Delete one expense** or **delete the whole month**.
- **Input validation:** wrong or non-numeric input is rejected and asked again, with the allowed range shown.

## 4. Algorithm / Pseudocode

```
START
  Ask month and year (validated)
  Ask monthly budget
  Load earlier expenses from file expenses_<month>_<year>.txt (if it exists)

  REPEAT
    Show menu: 1 Add, 2 Summary, 3 Delete one, 4 Delete month, 5 Exit
    Read choice

    IF choice == 1 (Add)
        total = sum of existing expenses
        Ask how many expenses to add
        FOR each new expense
            Ask category (1 to 7) and amount
            total = total + amount
            IF amount > 20% of budget       -> print careless purchase warning
            IF total > budget               -> print budget exceeded warning
            ELSE IF total >= 80% of budget  -> print caution
        Save all expenses to file

    IF choice == 2 (Summary)
        FOR each expense: add to its category total and to the overall total
        Find the category with the largest total
        Print expense list, category-wise totals, total spent,
              remaining budget, highest category, budget status

    IF choice == 3 (Delete one)
        Show numbered list, ask which to delete
        Shift later expenses one place up, reduce count, save file

    IF choice == 4 (Delete month)
        Ask for confirmation, then delete the month's file
  UNTIL choice == 5

  Print goodbye message
END
```

The flowchart for this program is available in `flowchart.png`.

## 5. C Programming Concepts Used

- Variables, data types (`int`, `float`, `char`) and `#define` constants
- `struct` (to hold an expense's amount and category)
- Arrays: array of structures, 2D character arrays for category and month names
- Functions with parameters and return values
- Loops: `for`, `while`, `do-while`
- Conditionals: `if`, `else if`, `else`
- Input validation with the return value of `scanf`
- File handling: `fopen`, `fscanf`, `fprintf`, `fclose`, `remove`
- Formatted output with `printf` (`%-19s`, `%.2f`) and `sprintf` to build file names

## 6. How to Compile and Run

Make sure GCC is installed, then run:

```
gcc budget_buddy.c -o budget_buddy
./budget_buddy
```

On Windows (MinGW):

```
gcc budget_buddy.c -o budget_buddy.exe
budget_buddy.exe
```

**Using the program:** enter the month number, the year and your budget, then use the menu. Expenses are saved automatically in `expenses_<month>_<year>.txt` in the same folder.

## 7. Sample Test Cases

All "Actual Output" results below come from compiling and running `budget_buddy.c`.

### Test Case 1: Normal use, within budget

**Input:** Month 10, year 2026, budget Rs. 5000. Add 4 expenses: Food 300, Travel 150, Books 600, Entertainment 1200. Then view summary.

| | Output |
|---|---|
| **Expected** | Total Rs. 2250.00, remaining Rs. 2750.00, highest category Entertainment, "within your budget". The Entertainment expense (1200) is more than 20% of 5000, so a careless purchase warning appears. |
| **Actual** | Matches expected (see below). |

```
Warning: This expense is more than 20% of your budget!
Expenses saved successfully.

Expense Summary:
1: Food                Rs 300.00
2: Travel              Rs 150.00
3: Books               Rs 600.00
4: Entertainment       Rs 1200.00

category-wise totals:
Food                Rs 300.00
Travel              Rs 150.00
Books               Rs 600.00
Entertainment       Rs 1200.00
Subscriptions       Rs 0.00
Mobile and Internet Rs 0.00
Others              Rs 0.00

Total spent      : Rs. 2250.00
Remaining budget : Rs. 2750.00
Highest spending : Entertainment

 Budget Status
 You are within your budget.
```

### Test Case 2: Budget exceeded

**Input:** Month 11, year 2026, budget Rs. 1000. Add 3 expenses: Food 400, Mobile and Internet 350, Books 300. Then view summary.

| | Output |
|---|---|
| **Expected** | Total Rs. 1050.00, remaining Rs. -50.00, highest category Food, budget exceeded warning for Rs. 50.00. |
| **Actual** | Matches expected (see below). |

```
WARNING: Budget exceeded by Rs. 50.00!
Expenses saved successfully.

Total spent      : Rs. 1050.00
Remaining budget : Rs. -50.00
Highest spending : Food

 Budget Status
WARNING: Budget exceeded by Rs. 50.00!
```

### Test Case 3: Invalid input handling

**Input:** Month `13`, then `abc`, then `3`; year `2026`; budget `-5`.

| | Output |
|---|---|
| **Expected** | Each wrong value is rejected with a message and the question is asked again. |
| **Actual** | Matches expected (see below). |

```
Which month do you want to track? Enter the month number (1 to 12): Wrong input! 13 is not between 1 and 12.
Which month do you want to track? Enter the month number (1 to 12): Wrong input! Please type a number.
Which month do you want to track? Enter the month number (1 to 12): Which year is that? Enter the year (2000 to 2100):
Great! You are tracking March 2026.
Enter your total budget for this month in Rs. (1.00 to 1000000.00): Wrong input! -5.00 is not between 1.00 and 1000000.00.
```

### Test Case 4: Saving, reloading and deleting an expense

**Input:** Month 12, year 2026, budget Rs. 2000. Add Food 100 and Travel 200, exit. Run again with the same month and year, delete expense number 1.

| | Output |
|---|---|
| **Expected** | File holds both expenses. On the second run both are loaded; after deleting expense 1 only Travel 200 remains. |
| **Actual** | Matches expected (see below). |

```
File after first run:        Second run:
100.00 0                     Welcome back! 2 earlier expenses loaded.
200.00 1                     1: Food                Rs 100.00
                             2: Travel              Rs 200.00
                             Deleted: Food Rs 100.00

File after delete:
200.00 1
```

## 8. Possible Future Enhancements

- Weekly and daily spending limits
- Category-wise budgets (for example, a separate limit for entertainment)
- Monthly report comparing this month to the last
- Savings goal tracker
