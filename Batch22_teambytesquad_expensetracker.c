#include <stdio.h>
#define max 100 //no of expenses
#define categories 7 //no of categories
struct expense
{
    float amount;
    int category;
};
char cat[categories][20] = {"Food", "Travel", "Books", "Entertainment", "Subscriptions", "Mobile and Internet", "Others"};
char monthname[12][10] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
//reads a whole number between low and high, shows the range and asks again if the input is wrong
int readint(char msg[], int low, int high)
{
    int x, ok;
    do
    {
        printf("%s (%d to %d): ", msg, low, high);
        ok = scanf("%d", &x);
        while (getchar() != '\n');   // throw away the rest of the line
        if (ok != 1)
        {
            printf("Wrong input! Please type a number.\n");
        }
        else if (x < low || x > high)
        {
            printf("Wrong input! %d is not between %d and %d.\n", x, low, high);
        }
    } while (ok != 1 || x < low || x > high);
    return x;
}
//same thing for a decimal number
float readfloat(char msg[], float low, float high)
{
    float x;
    int ok;
    do
    {
        printf("%s (%.2f to %.2f): ", msg, low, high);
        ok = scanf("%f", &x);
        while (getchar() != '\n');
        if (ok != 1)
        {
            printf("Wrong input! Please type a number.\n");
        }
        else if (x < low || x > high)
        {
            printf("Wrong input! %.2f is not between %.2f and %.2f.\n", x, low, high);
        }
    } while (ok != 1 || x < low || x > high);
    return x;
}
//reads the previous expenses of this month
int readexpenses(struct expense e[], char filename[])
{
    FILE *fp = fopen(filename, "r");
    int n = 0;
    if (fp == NULL)
    {
        printf("No earlier expenses found for this month. Starting fresh!\n");
        return 0;
    }
    while (n < max && fscanf(fp, "%f %d", &e[n].amount, &e[n].category) == 2)
    {
        n++;
    }
    fclose(fp);
    printf("Welcome back! %d earlier expenses loaded.\n", n);
    return n;
}
//writes the expenses to a file
void savexpenses(struct expense e[], int n, char filename[])
{
    FILE *fp = fopen(filename, "w");
    int i;
    if (fp == NULL)
    {
        printf("Could not save the expenses!\n");
        return;
    }
    for (i = 0; i < n; i++)
    {
        fprintf(fp, "%.2f %d\n", e[i].amount, e[i].category);
    }
    fclose(fp);
    printf("Expenses saved successfully.\n");
}
// add new expenses
int addexpense(struct expense e[], int n , float budget)
{
    int count , i , j , c;
    float total = 0;
    for (i = 0; i < n; i++)
    {
        total = total + e[i].amount;   // money already spent this month
    }
    if (n == max)
    {
        printf("\nThe list is full (%d expenses). No more can be added.\n", max);
        return n;
    }
    printf("\nYou can add up to %d more expenses (enter 0 to go back to the menu).\n", max - n);
    count = readint("How many expenses do you want to add", 0, max - n);
    for(i = n ; i<n + count ; i++)
    {
        printf("\n--- Expense %d ---\n", i + 1);
        for (j = 0; j < categories; j++)
        {
            printf("%d. %s\n", j + 1, cat[j]);
        }
        c = readint("Choose a category number", 1, categories);
        e[i].category = c - 1; // store category index
        e[i].amount = readfloat("Amount spent in Rs.", 0.01, 100000);
        total = total + e[i].amount;
        if (e[i].amount > 0.20 * budget) // check if expense is more than 20% of budget
        {
            printf("Warning: This expense is more than 20%% of your budget!\n");
        }
        if (total > budget)
        {
            printf("WARNING: Budget exceeded by Rs. %.2f!\n", total - budget);
        }
        else if (total >= 0.80 * budget)
        {
            printf("CAUTION: You have used 80%% or more of your budget.\n");
        }
    }
    return n + count;
}
// delete an expense
int deleteexpense(struct expense e[], int n)
{
    int i , d;
    if (n == 0)
    {
        printf("\nThere are no expenses to delete.\n");
        return n;
    }
    printf("\nYour expenses:\n");
    for (i = 0; i < n; i++)
    {
        printf("%d: %-19s Rs %.2f\n", i + 1, cat[e[i].category], e[i].amount);
    }
    printf("(Enter 0 to go back to the menu without deleting.)\n");
    d = readint("Enter the number of the expense to delete", 0, n);
    if (d == 0)
    {
        return n;
    }
    printf("Deleted: %s Rs %.2f\n", cat[e[d - 1].category], e[d - 1].amount);
    for (i = d - 1; i < n - 1; i++)
    {
        e[i] = e[i + 1];   // move the later expenses one place up
    }
    return n - 1;
}
// delete all the expenses of the month
int deletemonth(int n, char filename[])
{
    int sure;
    if (n == 0)
    {
        printf("\nThere are no expenses in this month to delete.\n");
        return n;
    }
    printf("\nThis will delete ALL %d expenses of this month for good.\n", n);
    printf("1. Yes, delete everything\n");
    printf("2. No, go back\n");
    sure = readint("Are you sure? Enter your choice", 1, 2);
    if (sure == 1)
    {
        remove(filename);   // delete the file of this month
        printf("All expenses of this month have been deleted.\n");
        return 0;
    }
    printf("Nothing was deleted.\n");
    return n;
}
void summary(struct expense e[] , int n , float budget)
{
    float categorytotal[categories] = {0};
    float total = 0;
    int i , highest = 0;
    for (i = 0; i < n; i++)
    {
        categorytotal[e[i].category] = categorytotal[e[i].category] + e[i].amount;
        total = total + e[i].amount;
    }
    for (i = 1; i < categories; i++)
    {
        if (categorytotal[i] > categorytotal[highest])
        {
            highest = i;
        }
    }

    printf("\nExpense Summary:\n");
    for(i = 0; i < n; i++)
    {
        printf("%d: %-19s Rs %.2f\n", i + 1, cat[e[i].category], e[i].amount);
    }

    printf("\ncategory-wise totals:\n");
    for(i = 0; i < categories; i++)
    {
        printf("%-19s Rs %.2f\n", cat[i], categorytotal[i]);
    }

    printf("\nTotal spent      : Rs. %.2f\n", total);
    printf("Remaining budget : Rs. %.2f\n", budget - total);
    if (total > 0)
    {
        printf("Highest spending : %s\n", cat[highest]);
    }

    printf("\n Budget Status\n");
    if (total > budget)
    {
        printf("WARNING: Budget exceeded by Rs. %.2f!\n", total - budget);
    }
    else if (total >= 0.80 * budget)
    {
        printf("CAUTION: You have used 80%% or more of your budget.\n");
    }
    else
    {
        printf(" You are within your budget.\n");
    }
}
int main()
{
    struct expense e[max];
    float budget;
    int n, month, year, choice;
    char filename[30];

    printf("=============================================\n");
    printf("           WELCOME TO BUDGET BUDDY\n");
    printf("=============================================\n");
    printf("Keep track of your spending, stay within your\n");
    printf("budget and see where your money goes.\n");
    printf("\nLet's set up the month you want to track.\n\n");

    month = readint("Which month do you want to track? Enter the month number", 1, 12);
    year = readint("Which year is that? Enter the year", 2000, 2100);
    printf("\nGreat! You are tracking %s %d.\n", monthname[month - 1], year);
    sprintf(filename, "expenses_%d_%d.txt", month, year);   // one file for each month

    budget = readfloat("Enter your total budget for this month in Rs.", 1, 1000000);
    n = readexpenses(e, filename);               /* old expenses from the file */

    do
    {
        printf("\n------ MAIN MENU: %s %d ------\n", monthname[month - 1], year);
        printf("1. Add expenses\n");
        printf("2. View summary\n");
        printf("3. Delete an expense\n");
        printf("4. Delete the entire month\n");
        printf("5. Exit\n");
        choice = readint("What would you like to do? Enter your choice", 1, 5);
        if (choice == 1)
        {
            n = addexpense(e, n, budget);        /* new expenses from the user */
            savexpenses(e, n, filename);         /* write everything back */
        }
        else if (choice == 2)
        {
            summary(e, n, budget);
        }
        else if (choice == 3)
        {
            n = deleteexpense(e, n);             /* remove one expense */
            savexpenses(e, n, filename);         /* write everything back */
        }
        else if (choice == 4)
        {
            n = deletemonth(n, filename);        /* remove the whole month */
        }
    } while (choice != 5);

    printf("\nThank you for using Budget Buddy. Spend wisely!\n");
    return 0;
} 