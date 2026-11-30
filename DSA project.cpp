#include <stdio.h>
#include <time.h>

#define MAX 1000

typedef struct {
    long long comparisons;
    long long moves;
    double timeTaken;
} Performance;

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = source[i];
}

void displayArray(int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

// 1. Bubble Sort
void bubbleSort(int a[], int n, Performance *p) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            p->comparisons++;
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                p->moves += 3;
            }
        }
    }
}

// 2. Selection Sort
void selectionSort(int a[], int n, Performance *p) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            p->comparisons++;
            if (a[j] < a[min])
                min = j;
        }

        if (min != i) {
            int temp = a[i];
            a[i] = a[min];
            a[min] = temp;
            p->moves += 3;
        }
    }
}

// 3. Insertion Sort
void insertionSort(int a[], int n, Performance *p) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0) {
            p->comparisons++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                p->moves++;
                j--;
            } else {
                break;
            }
        }

        a[j + 1] = key;
        p->moves++;
    }
}

// 4. Quick Sort
int partition(int a[], int low, int high, Performance *p) {
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        p->comparisons++;

        if (a[j] < pivot) {
            i++;
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            p->moves += 3;
        }
    }

    int temp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = temp;
    p->moves += 3;

    return i + 1;
}

void quickSort(int a[], int low, int high, Performance *p) {
    if (low < high) {
        int pi = partition(a, low, high, p);
        quickSort(a, low, pi - 1, p);
        quickSort(a, pi + 1, high, p);
    }
}

// 5. Heap Sort
void heapify(int a[], int n, int i, Performance *p) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        p->comparisons++;
        if (a[left] > a[largest])
            largest = left;
    }

    if (right < n) {
        p->comparisons++;
        if (a[right] > a[largest])
            largest = right;
    }

    if (largest != i) {
        int temp = a[i];
        a[i] = a[largest];
        a[largest] = temp;
        p->moves += 3;

        heapify(a, n, largest, p);
    }
}

void heapSort(int a[], int n, Performance *p) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i, p);

    for (int i = n - 1; i > 0; i--) {
        int temp = a[0];
        a[0] = a[i];
        a[i] = temp;
        p->moves += 3;

        heapify(a, i, 0, p);
    }
}

// Function to execute and measure sorting
void runSort(int original[], int n, int a[],
             Performance *p, int choice) {
    clock_t start, end;

    p->comparisons = 0;
    p->moves = 0;

    copyArray(original, a, n);

    start = clock();

    switch (choice) {
        case 1:
            bubbleSort(a, n, p);
            break;
        case 2:
            selectionSort(a, n, p);
            break;
        case 3:
            insertionSort(a, n, p);
            break;
        case 4:
            quickSort(a, 0, n - 1, p);
            break;
        case 5:
            heapSort(a, n, p);
            break;
    }

    end = clock();

    p->timeTaken =
        (double)(end - start) / CLOCKS_PER_SEC;
}

int main() {
    int original[MAX], a[MAX];
    int n, choice;
    Performance p[5];

    const char *names[] = {
        "Bubble Sort",
        "Selection Sort",
        "Insertion Sort",
        "Quick Sort",
        "Heap Sort"
    };

    do {
        printf("\n====================================\n");
        printf(" DSA ALGORITHM PERFORMANCE SYSTEM\n");
        printf("====================================\n");
        printf("1. Enter Array Elements\n");
        printf("2. Display Original Array\n");
        printf("3. Bubble Sort\n");
        printf("4. Selection Sort\n");
        printf("5. Insertion Sort\n");
        printf("6. Quick Sort\n");
        printf("7. Heap Sort\n");
        printf("8. Compare All Algorithms\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        if (choice == 1) {
            printf("Enter number of elements (1-%d): ", MAX);
            scanf("%d", &n);

            if (n < 1 || n > MAX) {
                printf("Invalid array size!\n");
                n = 0;
                continue;
            }

            printf("Enter %d elements:\n", n);
            for (int i = 0; i < n; i++)
                scanf("%d", &original[i]);

            printf("Array entered successfully!\n");
        }

        else if (choice == 2) {
            if (n < 1) {
                printf("Please enter array first!\n");
                continue;
            }
            printf("Original Array: ");
            displayArray(original, n);
        }

        else if (choice >= 3 && choice <= 7) {
            if (n < 1) {
                printf("Please enter array first!\n");
                continue;
            }

            runSort(original, n, a, &p[choice - 3],
                    choice - 2);

            printf("\nSorted Array: ");
            displayArray(a, n);

            printf("Comparisons: %lld\n",
                   p[choice - 3].comparisons);
            printf("Data Moves: %lld\n",
                   p[choice - 3].moves);
            printf("Execution Time: %.8f seconds\n",
                   p[choice - 3].timeTaken);
        }

        else if (choice == 8) {
            if (n < 1) {
                printf("Please enter array first!\n");
                continue;
            }

            printf("\n========== PERFORMANCE COMPARISON ==========\n");

            for (int i = 0; i < 5; i++) {
                runSort(original, n, a, &p[i], i + 1);
            }

            printf("\n%-18s %-15s %-15s %-15s\n",
                   "Algorithm", "Comparisons",
                   "Data Moves", "Time(sec)");

            for (int i = 0; i < 5; i++) {
                printf("%-18s %-15lld %-15lld %.8f\n",
                       names[i],
                       p[i].comparisons,
                       p[i].moves,
                       p[i].timeTaken);
            }

            printf("\nAll algorithms executed successfully!\n");
        }

        else if (choice == 9) {
            printf("Thank you for using the system!\n");
        }

        else {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}