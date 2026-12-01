

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAXB 200
#define MAXS 50
#define MAXP 500
#define MAXSALE 2000

struct Book {
    int id;
    char title[50];
    char author[30];
    char publisher[30];
    char category[20];
    char isbn[20];
    float price;
    int qty;
};

struct Supplier {
    int id;
    char name[30];
    char phone[20];
    char address[40];
};

struct Purchase {
    int id;
    int supId;
    int bookId;
    int qty;
    float cost;
    float total;
    char date[11];
};

struct Sale {
    int billNo;
    int bookId;
    int qty;
    float price;
    float total;
    char date[11];
};

struct Book books[MAXB];
struct Supplier sups[MAXS];
struct Purchase purs[MAXP];
struct Sale sales[MAXSALE];

int bookCount = 0, supCount = 0, purCount = 0, saleCount = 0;

// ---------- small helper functions ----------

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(char msg[]) {
    int x;
    while (1) {
        printf("%s", msg);
        int r = scanf("%d", &x);
        if (r == EOF) exit(0);
        if (r == 1 && x >= 0) {
            clearBuffer();
            return x;
        }
        printf("Invalid input! Enter a positive number.\n");
        clearBuffer();
    }
}

float readFloat(char msg[]) {
    float x;
    while (1) {
        printf("%s", msg);
        int r = scanf("%f", &x);
        if (r == EOF) exit(0);
        if (r == 1 && x > 0) {
            clearBuffer();
            return x;
        }
        printf("Invalid input! Enter a number greater than 0.\n");
        clearBuffer();
    }
}


void readText(char msg[], char s[], int size) {
    while (1) {
        printf("%s", msg);
        if (fgets(s, size, stdin) == NULL) exit(0);
        s[strcspn(s, "\n")] = '\0';
        if (strlen(s) > 0) return;
        printf("This field cannot be empty!\n");
    }
}

int validISBN(char s[]) {
    int i, digits = 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (isdigit(s[i])) digits++;
        else if (s[i] != '-') return 0;
    }
    if (digits == 10 || digits == 13) return 1;
    return 0;
}

int validPhone(char s[]) {
    int i;
    if (strlen(s) < 6) return 0;
    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit(s[i]) && s[i] != '+' && s[i] != '-') return 0;
    }
    return 1;
}

int validDate(char s[]) {
    int i;
    if (strlen(s) != 10) return 0;
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (s[i] != '-') return 0;
        } else if (!isdigit(s[i])) return 0;
    }
    return 1;
}

void getToday(char d[]) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(d, 11, "%Y-%m-%d", tm);
}

int findBook(int id) {
    int i;
    for (i = 0; i < bookCount; i++) {
        if (books[i].id == id) return i;
    }
    return -1;
}

int findSupplier(int id) {
    int i;
    for (i = 0; i < supCount; i++) {
        if (sups[i].id == id) return i;
    }
    return -1;
}

void toLower(char from[], char to[]) {
    int i;
    for (i = 0; from[i] != '\0'; i++) to[i] = tolower(from[i]);
    to[i] = '\0';
}

void showHeader() {
    printf("\n%-6s %-28s %-18s %-12s %8s %5s\n", "ID", "Title", "Author", "Category", "Price", "Qty");
    printf("------------------------------------------------------------------------------\n");
}

void showRow(int i) {
    printf("%-6d %-28.28s %-18.18s %-12.12s %8.2f %5d\n", books[i].id, books[i].title,
           books[i].author, books[i].category, books[i].price, books[i].qty);
}

// ---------- file handling (REQ 20) ----------

void saveAll() {
    FILE *f;

    f = fopen("books.dat", "wb");
    if (f != NULL) {
        fwrite(&bookCount, sizeof(int), 1, f);
        fwrite(books, sizeof(struct Book), bookCount, f);
        fclose(f);
    }
    f = fopen("suppliers.dat", "wb");
    if (f != NULL) {
        fwrite(&supCount, sizeof(int), 1, f);
        fwrite(sups, sizeof(struct Supplier), supCount, f);
        fclose(f);
    }
    f = fopen("purchases.dat", "wb");
    if (f != NULL) {
        fwrite(&purCount, sizeof(int), 1, f);
        fwrite(purs, sizeof(struct Purchase), purCount, f);
        fclose(f);
    }
    f = fopen("sales.dat", "wb");
    if (f != NULL) {
        fwrite(&saleCount, sizeof(int), 1, f);
        fwrite(sales, sizeof(struct Sale), saleCount, f);
        fclose(f);
    }
}

void loadAll() {
    FILE *f;

    f = fopen("books.dat", "rb");
    if (f != NULL) {
        fread(&bookCount, sizeof(int), 1, f);
        fread(books, sizeof(struct Book), bookCount, f);
        fclose(f);
    }
    f = fopen("suppliers.dat", "rb");
    if (f != NULL) {
        fread(&supCount, sizeof(int), 1, f);
        fread(sups, sizeof(struct Supplier), supCount, f);
        fclose(f);
    }
    f = fopen("purchases.dat", "rb");
    if (f != NULL) {
        fread(&purCount, sizeof(int), 1, f);
        fread(purs, sizeof(struct Purchase), purCount, f);
        fclose(f);
    }
    f = fopen("sales.dat", "rb");
    if (f != NULL) {
        fread(&saleCount, sizeof(int), 1, f);
        fread(sales, sizeof(struct Sale), saleCount, f);
        fclose(f);
    }
}

// ---------- book functions ----------

// REQ 1, 2, 9 : add book with unique id
void addBook() {
    struct Book b;

    if (bookCount >= MAXB) {
        printf("Book list is full!\n");
        return;
    }
    while (1) {
        b.id = readInt("Enter book ID: ");
        if (b.id == 0) {
            printf("ID cannot be 0!\n");
        } else if (findBook(b.id) != -1) {
            printf("This book ID already exists!\n");
        } else break;
    }
    readText("Enter title: ", b.title, 50);
    readText("Enter author: ", b.author, 30);
    readText("Enter publisher: ", b.publisher, 30);
    readText("Enter category: ", b.category, 20);
    while (1) {
        readText("Enter ISBN (10 or 13 digits): ", b.isbn, 20);
        if (validISBN(b.isbn)) break;
        printf("Invalid ISBN!\n");
    }
    b.price = readFloat("Enter price: ");
    b.qty = readInt("Enter quantity: ");

    books[bookCount] = b;
    bookCount++;
    saveAll();
    printf("Book added successfully.\n");
}

// REQ 3 : update details
void updateBookDetails() {
    char temp[50];
    int id = readInt("Enter book ID to update: ");
    int i = findBook(id);

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("Current title: %s\n", books[i].title);
    printf("Press Enter to keep old value.\n");

    printf("New title: ");
    fgets(temp, 50, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(books[i].title, temp);

    printf("New author: ");
    fgets(temp, 30, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(books[i].author, temp);

    printf("New publisher: ");
    fgets(temp, 30, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(books[i].publisher, temp);

    printf("New category: ");
    fgets(temp, 20, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(books[i].category, temp);

    printf("New ISBN: ");
    fgets(temp, 20, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) {
        if (validISBN(temp)) strcpy(books[i].isbn, temp);
        else printf("Invalid ISBN, old one kept.\n");
    }
    saveAll();
    printf("Book updated.\n");
}

// REQ 4 : update price
void updateBookPrice() {
    int id = readInt("Enter book ID: ");
    int i = findBook(id);

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("Current price of %s = %.2f\n", books[i].title, books[i].price);
    books[i].price = readFloat("Enter new price: ");
    saveAll();
    printf("Price updated.\n");
}

// REQ 5 : search by id
void searchBookById() {
    int id = readInt("Enter book ID: ");
    int i = findBook(id);

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("\nID        : %d\n", books[i].id);
    printf("Title     : %s\n", books[i].title);
    printf("Author    : %s\n", books[i].author);
    printf("Publisher : %s\n", books[i].publisher);
    printf("Category  : %s\n", books[i].category);
    printf("ISBN      : %s\n", books[i].isbn);
    printf("Price     : %.2f\n", books[i].price);
    printf("Quantity  : %d\n", books[i].qty);
}

// REQ 6 : search by title
void searchBookByTitle() {
    char key[50], k2[50], t2[50];
    int i, found = 0;

    readText("Enter title to search: ", key, 50);
    toLower(key, k2);
    for (i = 0; i < bookCount; i++) {
        toLower(books[i].title, t2);
        if (strstr(t2, k2) != NULL) {
            if (found == 0) showHeader();
            showRow(i);
            found++;
        }
    }
    if (found == 0) printf("No book found with this title.\n");
}

// REQ 7 : view all books and stock
void viewAllBooks() {
    int i, total = 0;
    float value = 0;

    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }
    showHeader();
    for (i = 0; i < bookCount; i++) {
        showRow(i);
        total += books[i].qty;
        value += books[i].qty * books[i].price;
    }
    printf("------------------------------------------------------------------------------\n");
    printf("Total titles: %d, Total copies: %d, Stock value: %.2f\n", bookCount, total, value);
}

void availableBooksReport() {
    int i, found = 0;

    for (i = 0; i < bookCount; i++) {
        if (books[i].qty > 0) {
            if (found == 0) showHeader();
            showRow(i);
            found++;
        }
    }
    if (found == 0) printf("No book is in stock.\n");
}

// REQ 8 : remove book
void removeBook() {
    int id = readInt("Enter book ID to delete: ");
    int i = findBook(id);
    char ans;

    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("Delete \"%s\"? (y/n): ", books[i].title);
    scanf(" %c", &ans);
    clearBuffer();
    if (ans != 'y' && ans != 'Y') {
        printf("Cancelled.\n");
        return;
    }
    for (; i < bookCount - 1; i++) books[i] = books[i + 1];
    bookCount--;
    saveAll();
    printf("Book deleted.\n");
}

// ---------- sales (REQ 10, 11, 12, 13) ----------

void sellBooks() {
    int ids[20], qs[20], n = 0, i, billNo = 0;
    float amt[20], grand = 0;
    char date[11], cname[30];

    for (i = 0; i < saleCount; i++) {
        if (sales[i].billNo > billNo) billNo = sales[i].billNo;
    }
    billNo++;
    getToday(date);

    readText("Customer name: ", cname, 30);

    while (n < 20) {
        int id = readInt("Enter book ID (0 to finish): ");
        if (id == 0) break;
        int b = findBook(id);
        if (b == -1) {
            printf("Book not found!\n");
            continue;
        }
        printf("%s | Price: %.2f | Available: %d\n", books[b].title, books[b].price, books[b].qty);
        int q = readInt("Enter quantity: ");
        if (q == 0) {
            printf("Quantity must be at least 1!\n");
            continue;
        }
        if (q > books[b].qty) {
            printf("Not enough stock! Only %d available.\n", books[b].qty);
            continue;
        }
        if (saleCount >= MAXSALE) {
            printf("Sales record is full!\n");
            break;
        }
        // record the sale and reduce stock
        sales[saleCount].billNo = billNo;
        sales[saleCount].bookId = id;
        sales[saleCount].qty = q;
        sales[saleCount].price = books[b].price;
        sales[saleCount].total = books[b].price * q;
        strcpy(sales[saleCount].date, date);
        saleCount++;
        books[b].qty = books[b].qty - q;

        ids[n] = id;
        qs[n] = q;
        amt[n] = books[b].price * q;
        grand = grand + amt[n];
        n++;
    }
    if (n == 0) {
        printf("No book sold.\n");
        return;
    }
    printf("\n=========== BILL ===========\n");
    printf("Bill No : %d\n", billNo);
    printf("Date    : %s\n", date);
    printf("Customer: %s\n", cname);
    printf("----------------------------\n");
    for (i = 0; i < n; i++) {
        int b = findBook(ids[i]);
        printf("%-25.25s x%d = %.2f\n", books[b].title, qs[i], amt[i]);
    }
    printf("----------------------------\n");
    printf("TOTAL = %.2f\n", grand);
    printf("============================\n");
    saveAll();
}

// ---------- suppliers and purchases (REQ 14, 15) ----------

void addSupplier() {
    struct Supplier s;
    int i, maxId = 0;

    if (supCount >= MAXS) {
        printf("Supplier list is full!\n");
        return;
    }
    for (i = 0; i < supCount; i++) {
        if (sups[i].id > maxId) maxId = sups[i].id;
    }
    s.id = maxId + 1;
    readText("Supplier name: ", s.name, 30);
    while (1) {
        readText("Phone: ", s.phone, 20);
        if (validPhone(s.phone)) break;
        printf("Invalid phone number!\n");
    }
    readText("Address: ", s.address, 40);
    sups[supCount] = s;
    supCount++;
    saveAll();
    printf("Supplier added. ID = %d\n", s.id);
}

void viewSuppliers() {
    int i;

    if (supCount == 0) {
        printf("No supplier found.\n");
        return;
    }
    printf("\n%-5s %-25s %-15s %-30s\n", "ID", "Name", "Phone", "Address");
    for (i = 0; i < supCount; i++) {
        printf("%-5d %-25.25s %-15.15s %-30.30s\n", sups[i].id, sups[i].name, sups[i].phone, sups[i].address);
    }
}

void updateSupplier() {
    char temp[40];
    int id = readInt("Enter supplier ID: ");
    int i = findSupplier(id);

    if (i == -1) {
        printf("Supplier not found!\n");
        return;
    }
    printf("Press Enter to keep old value.\n");

    printf("New name: ");
    fgets(temp, 30, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(sups[i].name, temp);

    printf("New phone: ");
    fgets(temp, 20, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) {
        if (validPhone(temp)) strcpy(sups[i].phone, temp);
        else printf("Invalid phone, old one kept.\n");
    }

    printf("New address: ");
    fgets(temp, 40, stdin);
    temp[strcspn(temp, "\n")] = '\0';
    if (strlen(temp) > 0) strcpy(sups[i].address, temp);

    saveAll();
    printf("Supplier updated.\n");
}

void recordPurchase() {
    struct Purchase p;
    int i, maxId = 0;

    if (purCount >= MAXP) {
        printf("Purchase list is full!\n");
        return;
    }
    p.supId = readInt("Enter supplier ID: ");
    if (findSupplier(p.supId) == -1) {
        printf("Supplier not found! Add supplier first.\n");
        return;
    }
    p.bookId = readInt("Enter book ID: ");
    int b = findBook(p.bookId);
    if (b == -1) {
        printf("Book not found! Add book first.\n");
        return;
    }
    p.qty = readInt("Enter quantity purchased: ");
    if (p.qty == 0) {
        printf("Quantity must be at least 1!\n");
        return;
    }
    p.cost = readFloat("Enter cost per book: ");
    p.total = p.qty * p.cost;
    for (i = 0; i < purCount; i++) {
        if (purs[i].id > maxId) maxId = purs[i].id;
    }
    p.id = maxId + 1;
    getToday(p.date);

    purs[purCount] = p;
    purCount++;
    books[b].qty = books[b].qty + p.qty;   // stock increases
    saveAll();
    printf("Purchase saved. Total cost = %.2f, New stock = %d\n", p.total, books[b].qty);
}

// ---------- reports (REQ 16 - 19) ----------

void purchaseHistoryReport() {
    int i;
    float sum = 0;

    if (purCount == 0) {
        printf("No purchase record.\n");
        return;
    }
    printf("\n%-4s %-11s %-8s %-8s %-5s %-9s %-10s\n", "ID", "Date", "Supplier", "Book", "Qty", "Cost", "Total");
    for (i = 0; i < purCount; i++) {
        printf("%-4d %-11s %-8d %-8d %-5d %-9.2f %-10.2f\n", purs[i].id, purs[i].date,
               purs[i].supId, purs[i].bookId, purs[i].qty, purs[i].cost, purs[i].total);
        sum += purs[i].total;
    }
    printf("Total purchase cost = %.2f\n", sum);
}

void lowStockReport() {
    int i, found = 0;
    int limit = readInt("Show books with quantity less than or equal to: ");

    for (i = 0; i < bookCount; i++) {
        if (books[i].qty <= limit) {
            if (found == 0) showHeader();
            showRow(i);
            found++;
        }
    }
    if (found == 0) printf("No low stock book.\n");
}

void dailySalesReport() {
    char date[20];
    int i, found = 0, bills = 0, last = -1, units = 0;
    float revenue = 0;

    while (1) {
        printf("Enter date (YYYY-MM-DD): ");
        scanf("%19s", date);
        clearBuffer();
        if (validDate(date)) break;
        printf("Wrong date format! Example: 2026-12-01\n");
    }
    for (i = 0; i < saleCount; i++) {
        if (strcmp(sales[i].date, date) == 0) {
            if (found == 0) printf("\nBill  BookID  Qty  Price     Total\n");
            printf("%-5d %-7d %-4d %-9.2f %-9.2f\n", sales[i].billNo, sales[i].bookId,
                   sales[i].qty, sales[i].price, sales[i].total);
            if (sales[i].billNo != last) {
                bills++;
                last = sales[i].billNo;
            }
            units += sales[i].qty;
            revenue += sales[i].total;
            found++;
        }
    }
    if (found == 0) {
        printf("No sales on %s.\n", date);
        return;
    }
    printf("Bills: %d, Books sold: %d, Revenue: %.2f\n", bills, units, revenue);
}

void totalRevenueReport() {
    int i, bills = 0, last = -1, units = 0;
    float revenue = 0, spent = 0;

    for (i = 0; i < saleCount; i++) {
        if (sales[i].billNo != last) {
            bills++;
            last = sales[i].billNo;
        }
        units += sales[i].qty;
        revenue += sales[i].total;
    }
    for (i = 0; i < purCount; i++) spent += purs[i].total;

    printf("\nTotal bills        : %d\n", bills);
    printf("Total books sold   : %d\n", units);
    printf("Total revenue      : %.2f\n", revenue);
    printf("Total purchase cost: %.2f\n", spent);
}

// ---------- menus and login ----------

void adminMenu() {
    int ch;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add book\n");
        printf("2. Update book details\n");
        printf("3. Update book price\n");
        printf("4. Search book by ID\n");
        printf("5. Search book by title\n");
        printf("6. View all books\n");
        printf("7. Remove book\n");
        printf("8. Sell books (bill)\n");
        printf("9. Add supplier\n");
        printf("10. View suppliers\n");
        printf("11. Update supplier\n");
        printf("12. Record purchase (add stock)\n");
        printf("13. Purchase history\n");
        printf("14. Low stock report\n");
        printf("15. Daily sales report\n");
        printf("16. Total revenue report\n");
        printf("17. Available books report\n");
        printf("0. Save and exit\n");
        ch = readInt("Enter choice: ");

        switch (ch) {
            case 1: addBook(); break;
            case 2: updateBookDetails(); break;
            case 3: updateBookPrice(); break;
            case 4: searchBookById(); break;
            case 5: searchBookByTitle(); break;
            case 6: viewAllBooks(); break;
            case 7: removeBook(); break;
            case 8: sellBooks(); break;
            case 9: addSupplier(); break;
            case 10: viewSuppliers(); break;
            case 11: updateSupplier(); break;
            case 12: recordPurchase(); break;
            case 13: purchaseHistoryReport(); break;
            case 14: lowStockReport(); break;
            case 15: dailySalesReport(); break;
            case 16: totalRevenueReport(); break;
            case 17: availableBooksReport(); break;
            case 0: break;
            default: printf("Wrong choice!\n");
        }
    } while (ch != 0);
}

void staffMenu() {
    int ch;
    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Search book by ID\n");
        printf("2. Search book by title\n");
        printf("3. View all books\n");
        printf("4. Sell books (bill)\n");
        printf("5. Available books report\n");
        printf("0. Save and exit\n");
        ch = readInt("Enter choice: ");

        switch (ch) {
            case 1: searchBookById(); break;
            case 2: searchBookByTitle(); break;
            case 3: viewAllBooks(); break;
            case 4: sellBooks(); break;
            case 5: availableBooksReport(); break;
            case 0: break;
            default: printf("Wrong choice!\n");
        }
    } while (ch != 0);
}

// returns 1 for admin, 2 for staff, 0 for exit
int login() {
    char pass[30];
    int ch, tries;

    while (1) {
        printf("\n===== BOOK SHOP MANAGEMENT SYSTEM =====\n");
        printf("1. Admin login\n");
        printf("2. Staff login\n");
        printf("0. Exit\n");
        ch = readInt("Enter choice: ");
        if (ch == 0) return 0;
        if (ch != 1 && ch != 2) {
            printf("Wrong choice!\n");
            continue;
        }
        for (tries = 1; tries <= 3; tries++) {
            printf("Enter password: ");
            scanf("%29s", pass);
            clearBuffer();
            if (ch == 1 && strcmp(pass, "admin123") == 0) return 1;
            if (ch == 2 && strcmp(pass, "staff123") == 0) return 2;
            printf("Wrong password! (%d/3)\n", tries);
        }
    }
}

int main() {
    int role;

    loadAll();
    role = login();
    if (role == 1) adminMenu();
    else if (role == 2) staffMenu();
    saveAll();
    printf("Data saved. Goodbye!\n");
    return 0;
}

































