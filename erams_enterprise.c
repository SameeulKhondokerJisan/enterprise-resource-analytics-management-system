#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

/* =========================================================
   ENTERPRISE RESOURCE & ANALYTICS MANAGEMENT SYSTEM
   ========================================================= */

/* ======================= STRUCTURES ======================= */

typedef struct {
    int id;
    char username[30];
    unsigned long password_hash;
    int role;   // 1=SuperAdmin
} User;

typedef struct {
    int id;
    char name[50];
    char department[50];
    float base_salary;
    int attendance_days;
    int performance_score;
} Employee;

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
    int reorder_level;
} Item;

typedef struct {
    int id;
    int item_id;
    int quantity;
    float total_amount;
    char timestamp[30];
} Sale;

/* ======================= UTILITIES ======================= */

unsigned long hashPassword(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

void logActivity(const char *msg) {
    FILE *fp = fopen("logs.txt", "a");
    if (!fp) return;

    time_t t = time(NULL);
    fprintf(fp, "%s - %s\n", ctime(&t), msg);
    fprintf(fp, "--------------------------------\n");
    fclose(fp);
}

/* ======================= AUTH ======================= */

void initializeAdmin() {
    FILE *fp = fopen("users.dat", "rb");
    if (fp) {
        fclose(fp);
        return;
    }

    fp = fopen("users.dat", "wb");
    User admin = {1, "admin", 0, 1};
    admin.password_hash = hashPassword("admin123");
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login() {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    hash = hashPassword(password);

    FILE *fp = fopen("users.dat", "rb");
    if (!fp) return 0;

    while (fread(&u, sizeof(User), 1, fp)) {
        if (strcmp(u.username, username) == 0 && u.password_hash == hash) {
            fclose(fp);
            logActivity("User login successful.");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid credentials.\n");
    return 0;
}

/* ======================= EMPLOYEE ======================= */

void addEmployee() {
    FILE *fp = fopen("employees.dat", "ab");
    if (!fp) return;

    Employee e;

    printf("Employee ID: "); scanf("%d", &e.id);
    printf("Name: "); scanf(" %[^\n]", e.name);
    printf("Department: "); scanf(" %[^\n]", e.department);
    printf("Base Salary: "); scanf("%f", &e.base_salary);
    printf("Attendance Days: "); scanf("%d", &e.attendance_days);
    printf("Performance Score (1-10): "); scanf("%d", &e.performance_score);

    fwrite(&e, sizeof(Employee), 1, fp);
    fclose(fp);

    logActivity("Employee added.");
}

void viewEmployees() {
    FILE *fp = fopen("employees.dat", "rb");
    if (!fp) return;

    Employee e;

    printf("\n--- Employee Records ---\n");
    while (fread(&e, sizeof(Employee), 1, fp)) {
        printf("ID:%d | %s | Dept:%s | Salary:%.2f\n",
               e.id, e.name, e.department, e.base_salary);
    }

    fclose(fp);
}

float calculateNetSalary(Employee e) {
    float bonus = e.performance_score * 500;
    float attendance_bonus = e.attendance_days * 50;
    float tax = e.base_salary * 0.10;
    return e.base_salary + bonus + attendance_bonus - tax;
}

void payrollReport() {
    FILE *fp = fopen("employees.dat", "rb");
    if (!fp) return;

    Employee e;

    printf("\n--- Payroll Report ---\n");
    while (fread(&e, sizeof(Employee), 1, fp)) {
        printf("ID:%d | %s | Net Salary: %.2f\n",
               e.id, e.name, calculateNetSalary(e));
    }

    fclose(fp);
    logActivity("Payroll report generated.");
}

/* ======================= INVENTORY ======================= */

void addItem() {
    FILE *fp = fopen("inventory.dat", "ab");
    if (!fp) return;

    Item i;

    printf("Item ID: "); scanf("%d", &i.id);
    printf("Item Name: "); scanf(" %[^\n]", i.name);
    printf("Quantity: "); scanf("%d", &i.quantity);
    printf("Price: "); scanf("%f", &i.price);
    printf("Reorder Level: "); scanf("%d", &i.reorder_level);

    fwrite(&i, sizeof(Item), 1, fp);
    fclose(fp);

    logActivity("Inventory item added.");
}

void viewInventory() {
    FILE *fp = fopen("inventory.dat", "rb");
    if (!fp) return;

    Item i;

    printf("\n--- Inventory Records ---\n");
    while (fread(&i, sizeof(Item), 1, fp)) {
        printf("ID:%d | %s | Qty:%d | Price:%.2f",
               i.id, i.name, i.quantity, i.price);
        if (i.quantity <= i.reorder_level)
            printf("  **LOW STOCK**");
        printf("\n");
    }

    fclose(fp);
}

/* ======================= SALES ======================= */

void createSale() {
    FILE *ifp = fopen("inventory.dat", "rb+");
    FILE *sfp = fopen("sales.dat", "ab");

    if (!ifp || !sfp) return;

    int id, qty;
    Item i;

    printf("Item ID: "); scanf("%d", &id);
    printf("Quantity: "); scanf("%d", &qty);

    while (fread(&i, sizeof(Item), 1, ifp)) {
        if (i.id == id) {
            if (i.quantity >= qty) {
                i.quantity -= qty;
                fseek(ifp, -sizeof(Item), SEEK_CUR);
                fwrite(&i, sizeof(Item), 1, ifp);

                Sale s;
                s.id = rand() % 100000;
                s.item_id = id;
                s.quantity = qty;
                s.total_amount = qty * i.price;

                time_t now = time(NULL);
                strcpy(s.timestamp, ctime(&now));

                fwrite(&s, sizeof(Sale), 1, sfp);

                printf("Sale successful. Total: %.2f\n", s.total_amount);
                logActivity("Sale processed.");
            } else {
                printf("Insufficient stock.\n");
            }
            break;
        }
    }

    fclose(ifp);
    fclose(sfp);
}

/* ======================= ANALYTICS ======================= */

void salesAnalytics() {
    FILE *fp = fopen("sales.dat", "rb");
    if (!fp) return;

    Sale s;
    float arr[500];
    int n = 0;

    while (fread(&s, sizeof(Sale), 1, fp) && n < 500) {
        arr[n++] = s.total_amount;
    }

    fclose(fp);

    if (n == 0) {
        printf("No sales data.\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i];

    float mean = sum / n;

    float variance = 0;
    for (int i = 0; i < n; i++)
        variance += pow(arr[i] - mean, 2);

    variance /= n;
    float std = sqrt(variance);

    printf("\n--- Sales Analytics ---\n");
    printf("Transactions: %d\n", n);
    printf("Average Sale: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std);

    logActivity("Analytics generated.");
}

/* ======================= MAIN ======================= */

int main() {
    initializeAdmin();

    printf("=== ERAMS ENTERPRISE SYSTEM ===\n");

    if (!login()) return 0;

    int choice;

    while (1) {
        printf("\n1.Add Employee\n");
        printf("2.View Employees\n");
        printf("3.Payroll Report\n");
        printf("4.Add Item\n");
        printf("5.View Inventory\n");
        printf("6.Create Sale\n");
        printf("7.Sales Analytics\n");
        printf("8.Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: payrollReport(); break;
            case 4: addItem(); break;
            case 5: viewInventory(); break;
            case 6: createSale(); break;
            case 7: salesAnalytics(); break;
            case 8:
                logActivity("System exited.");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}