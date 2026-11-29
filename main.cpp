#include <iostream>
#include <string>
using namespace std;

const int MAX = 50;

// Function prototypes
bool hasLetter(string text);
float getTotal(float amounts[], int count);
void addExpense(string names[], float amounts[], int *pCount);
void viewExpenses(string names[], float amounts[], int count);
void showSummary(string names[], float amounts[], int count, float pocketMoney);
void investmentSuggestion(float amounts[], int count, float pocketMoney);
void deleteExpense(string names[], float amounts[], int *pCount);
void clearExpenses(int *pCount);
void printFinalSummary(string names[], float amounts[], int count, float pocketMoney);

int main()
{
    string names[MAX];
    float amounts[MAX];
    int count = 0;
    float pocketMoney;
    int choice;

    // Pointers: count aur pocketMoney ka address store karne ke liye
    int *pCount = &count;
    float *pPocketMoney = &pocketMoney;

    cout << "=== HOSTEL EXPENSE MANAGER ===\n";
    cout << "Enter monthly pocket money: Rs. ";
    cin >> *pPocketMoney;

    while (cin.fail() || *pPocketMoney <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid! Enter positive amount: Rs. ";
        cin >> *pPocketMoney;
    }

    do
    {
        cout << "\n--- MENU ---\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Total, Savings & High/Low\n";
        cout << "4. Investment Suggestion\n";
        cout << "5. Delete One Expense\n";
        cout << "6. Clear All Expenses\n";
        cout << "7. Exit & Final Summary\n";
        cout << "Choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Enter a number (1-7).\n";
            continue;
        }

        if (choice == 1) addExpense(names, amounts, pCount);
        else if (choice == 2) viewExpenses(names, amounts, count);
        else if (choice == 3) showSummary(names, amounts, count, pocketMoney);
        else if (choice == 4) investmentSuggestion(amounts, count, pocketMoney);
        else if (choice == 5) deleteExpense(names, amounts, pCount);
        else if (choice == 6) clearExpenses(pCount);
        else if (choice == 7) printFinalSummary(names, amounts, count, pocketMoney);
        else cout << "Invalid choice!\n";

    } while (choice != 7);

    return 0;
}

// Check karta hai ke naam mein kam az kam aik alphabet ho
bool hasLetter(string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        if ((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z'))
            return true;
    }
    return false;
}

// Saare expenses ka total return karta hai
float getTotal(float amounts[], int count)
{
    float total = 0;
    for (int i = 0; i < count; i++)
        total += amounts[i];
    return total;
}

// 1. Add Expense (pointer *pCount se main ka count barhta hai)
void addExpense(string names[], float amounts[], int *pCount)
{
    if (*pCount >= MAX)
    {
        cout << "Limit full!\n";
        return;
    }

    cout << "Expense name: ";
    getline(cin >> ws, names[*pCount]);
    while (!hasLetter(names[*pCount]))
    {
        cout << "Enter valid name (letters): ";
        getline(cin >> ws, names[*pCount]);
    }

    cout << "Amount: Rs. ";
    cin >> amounts[*pCount];
    while (cin.fail() || amounts[*pCount] <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter positive amount: Rs. ";
        cin >> amounts[*pCount];
    }

    (*pCount)++;
    cout << "Added! Total items: " << *pCount << endl;
}

// 2. View Expenses
void viewExpenses(string names[], float amounts[], int count)
{
    if (count == 0)
    {
        cout << "No expenses yet.\n";
        return;
    }
    for (int i = 0; i < count; i++)
        cout << i + 1 << ". " << names[i] << " : Rs. " << amounts[i] << endl;
}

// 3. Summary, 80% Alert & High/Low
void showSummary(string names[], float amounts[], int count, float pocketMoney)
{
    float total = getTotal(amounts, count);
    float savings = pocketMoney - total;

    cout << "Pocket Money: Rs. " << pocketMoney << endl;
    cout << "Total Spent : Rs. " << total << endl;
    cout << "Savings     : Rs. " << savings << endl;

    if (savings < 0)
        cout << "Warning: Overspent by Rs. " << -savings << "!\n";
    else if (total >= 0.8 * pocketMoney)
        cout << "Alert: 80% or more budget used!\n";

    if (count > 0)
    {
        int high = 0, low = 0;
        for (int i = 1; i < count; i++)
        {
            if (amounts[i] > amounts[high]) high = i;
            if (amounts[i] < amounts[low]) low = i;
        }
        cout << "Highest: " << names[high] << " (Rs. " << amounts[high] << ")\n";
        cout << "Lowest : " << names[low] << " (Rs. " << amounts[low] << ")\n";
    }
}

// 4. Investment Suggestion
void investmentSuggestion(float amounts[], int count, float pocketMoney)
{
    float savings = pocketMoney - getTotal(amounts, count);

    if (savings <= 0) cout << "No savings left.\n";
    else if (savings < 1000) cout << "Suggestion: JazzCash / EasyPaisa savings.\n";
    else if (savings < 5000) cout << "Suggestion: Student bank savings account.\n";
    else cout << "Suggestion: Bank savings + National Savings Certificate.\n";
}

// 5. Delete One Expense (left shift + pointer *pCount)
void deleteExpense(string names[], float amounts[], int *pCount)
{
    if (*pCount == 0)
    {
        cout << "Nothing to delete.\n";
        return;
    }

    viewExpenses(names, amounts, *pCount);
    int del;
    cout << "Item number to delete: ";
    cin >> del;

    if (cin.fail() || del < 1 || del > *pCount)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid number!\n";
        return;
    }

    for (int i = del - 1; i < *pCount - 1; i++)
    {
        names[i] = names[i + 1];
        amounts[i] = amounts[i + 1];
    }
    (*pCount)--;
    cout << "Deleted!\n";
}

// 6. Clear All (pointer *pCount)
void clearExpenses(int *pCount)
{
    *pCount = 0;
    cout << "All cleared!\n";
}

// 7. Final Summary
void printFinalSummary(string names[], float amounts[], int count, float pocketMoney)
{
    float total = getTotal(amounts, count);
    float savings = pocketMoney - total;

    cout << "\n=== FINAL SUMMARY ===\n";
    viewExpenses(names, amounts, count);
    cout << "Pocket Money: Rs. " << pocketMoney << " | Spent: Rs. " << total << " | Savings: Rs. " << savings << endl;
}
