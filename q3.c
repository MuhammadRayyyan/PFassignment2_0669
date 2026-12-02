#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n) {
    return (struct Book *)malloc(n * sizeof(struct Book));
}

void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &books[i].id);
        getchar();
        printf("Title: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';
        printf("Price: ");
        scanf("%f", &books[i].price);
        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("\n%-6s | %-25s | %-10s | %-5s\n", "ID", "Title", "Price", "Qty");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-6d | %-25s | %-10.2f | %-5d\n",
               books[i].id, books[i].title, books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    float total = 0.0;
    for (int i = 0; i < n; i++) {
        total += books[i].price * books[i].quantity;
    }
    return total;
}

int findMostExpensive(struct Book *books, int n) {
    int maxIdx = 0;
    for (int i = 1; i < n; i++) {
        if (books[i].price > books[maxIdx].price) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

float calculateMedianPrice(struct Book *books, int n) {
    float *prices = (float *)malloc(n * sizeof(float));
    for (int i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (prices[j] > prices[j + 1]) {
                float temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    float median;
    if (n % 2 == 1) {
        median = prices[n / 2];
    } else {
        median = (prices[n / 2 - 1] + prices[n / 2]) / 2.0;
    }

    free(prices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    *reorderCount = 0;
    float totalCost = 0.0;

    printf("\nReorder report (stock below 5, restock to 10 copies):\n");
    for (int i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            int toOrder = 10 - books[i].quantity;
            float cost = toOrder * (books[i].price * 0.80);
            printf("%s - order %d copies - Rs. %.2f\n", books[i].title, toOrder, cost);
            totalCost += cost;
            (*reorderCount)++;
        }
    }

    if (*reorderCount == 0) {
        printf("No books need to be reordered.\n");
    }

    return totalCost;
}

int main() {
    int n;
    do {
        printf("Number of books: ");
        scanf("%d", &n);
        if (n <= 0) {
            printf("Please enter a number greater than 0.\n");
        }
    } while (n <= 0);

    struct Book *books = allocateBooks(n);
    if (books == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    inputBooks(books, n);
    displayBooks(books, n);

    float totalValue = calculateTotalValue(books, n);
    int maxIdx = findMostExpensive(books, n);
    float medianPrice = calculateMedianPrice(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", totalValue);
    printf("Most expensive book: %s (Rs. %.2f)\n", books[maxIdx].title, books[maxIdx].price);
    printf("Median price: Rs. %.2f\n", medianPrice);

    int reorderCount = 0;
    float totalReorderCost = calculateReorderCost(books, n, &reorderCount);

    if (reorderCount > 0) {
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", totalReorderCost);
    }

    free(books);
    return 0;
}
