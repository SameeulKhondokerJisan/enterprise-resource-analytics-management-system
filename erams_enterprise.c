#include <stdio.h>
#include <limits.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>


/* ===================== INPUT HELPERS ===================== */
/* Every read takes one whole line, so a wrong entry cannot leave text behind for the next prompt.
   A line longer than the field is refused and asked for again, never cut short and saved.
   Windows line endings (\r\n) are accepted. At the end of input (Ctrl+D, or a closed pipe)
   the program exits instead of looping. */

static void read_line(char *buf, size_t size) {
    for (;;) {
        if (!fgets(buf, (int)size, stdin)) {
            printf("\n");
            exit(EXIT_SUCCESS);
        }
        size_t len = strcspn(buf, "\n");
        int too_long = 0;
        if (buf[len] == '\n') {
            buf[len] = '\0';
        } else {
            /* The buffer filled up: the line fits only if its end comes next. */
            int c = getchar();
            if (c == '\r') {
                c = getchar();
            }
            if (c != '\n' && c != EOF) {
                too_long = 1;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
            }
        }
        len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        if (!too_long) {
            return;
        }
        printf("Too long (at most %lu characters). Try again: ", (unsigned long)(size - 1));
    }
}

static void read_int(int *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        long v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0 && v >= INT_MIN && v <= INT_MAX) {
            *out = (int)v;
            return;
        }
        printf("Please enter a whole number: ");
    }
}

static void read_float(float *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        float v = strtof(buf, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0) {
            *out = v;
            return;
        }
        printf("Please enter a number: ");
    }
}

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

void initializeAdmin(void) {
    FILE *fp = fopen("users.dat", "rb");
    if (fp) {
        fclose(fp);
        return;
    }

    fp = fopen("users.dat", "wb");

    if (!fp) {

        perror("Cannot create users.dat");

        exit(EXIT_FAILURE);

    }
    User admin = {1, "admin", 0, 1};
    admin.password_hash = hashPassword("admin123");
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login(void) {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    read_line(username, sizeof(username));
    printf("Password: ");
    read_line(password, sizeof(password));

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

void addEmployee(void) {
    FILE *fp = fopen("employees.dat", "ab");
    if (!fp) return;

    Employee e;

    printf("Employee ID: "); read_int(&e.id);
    printf("Name: "); read_line(e.name, sizeof(e.name));
    printf("Department: "); read_line(e.department, sizeof(e.department));
    printf("Base Salary: "); read_float(&e.base_salary);
    printf("Attendance Days: "); read_int(&e.attendance_days);
    printf("Performance Score (1-10): "); read_int(&e.performance_score);

    fwrite(&e, sizeof(Employee), 1, fp);
    fclose(fp);

    logActivity("Employee added.");
}

void viewEmployees(void) {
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

void payrollReport(void) {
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

void addItem(void) {
    FILE *fp = fopen("inventory.dat", "ab");
    if (!fp) return;

    Item i;

    printf("Item ID: "); read_int(&i.id);
    printf("Item Name: "); read_line(i.name, sizeof(i.name));
    printf("Quantity: "); read_int(&i.quantity);
    printf("Price: "); read_float(&i.price);
    printf("Reorder Level: "); read_int(&i.reorder_level);

    fwrite(&i, sizeof(Item), 1, fp);
    fclose(fp);

    logActivity("Inventory item added.");
}

void viewInventory(void) {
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

void createSale(void) {
    FILE *ifp = fopen("inventory.dat", "rb+");
    FILE *sfp = fopen("sales.dat", "ab");

    if (!ifp || !sfp) {

        if (ifp) fclose(ifp);
        if (sfp) fclose(sfp);

        printf("Could not open the data files.\n");

        return;

    }

    int id, qty;
    Item i;

    printf("Item ID: "); read_int(&id);
    printf("Quantity: "); read_int(&qty);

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
                snprintf(s.timestamp, sizeof(s.timestamp), "%s", ctime(&now));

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

void salesAnalytics(void) {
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

int main(void) {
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
        read_int(&choice);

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
