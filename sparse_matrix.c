#include <stdio.h>

// --- MOCK DATA FOR TESTING (Replaces sparse_utils.c) ---
#define MAX_LINES 10
#define MAX_WORDS 100

int matrix[MAX_LINES][MAX_WORDS] = {0};
int lineCount = 3;
int wordCount = 5;

void setup_test_data() {
    // Sentence 0: "data structures are fun"
    matrix[0][0] = 1; // "data"
    matrix[0][1] = 0; // "structures"
    // Sentence 1: "data is data"
    matrix[1][0] = 0; // "data" appears twice
    matrix[1][2] = 1; // "is"
    // Sentence 2: Empty or all zeros
}

// --- YOUR HASHING IMPLEMENTATION ---
typedef struct {
    int row;
    int col;
    int value;
    int is_occupied;
} SparseElement;

#define TABLE_SIZE 20 
SparseElement hash_table[TABLE_SIZE];

int hash_function(int r, int c) {
    return (r * 31 + c) % TABLE_SIZE;
}

void insert_element(int r, int c, int val) {
    int index = hash_function(r, c);
    int start_index = index;
    
    while (hash_table[index].is_occupied) {
        if (hash_table[index].row == r && hash_table[index].col == c) {
            hash_table[index].value = val;
            return;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == start_index) return; // Table full
    }
    
    hash_table[index].row = r;
    hash_table[index].col = c;
    hash_table[index].value = val;
    hash_table[index].is_occupied = 1;
}

void run_test() {
    setup_test_data();
    for (int i = 0; i < TABLE_SIZE; i++) hash_table[i].is_occupied = 0;

    printf("--- Starting Test ---\n");
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; j < wordCount; j++) {
            if (matrix[i][j] > 0) {
                insert_element(i, j, matrix[i][j]);
            }
        }
    }

    // Verification
    printf("Verifying stored elements:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i].is_occupied) {
            printf("Found at Table Index [%d]: Row %d, Col %d, Value %d\n", 
                    i, hash_table[i].row, hash_table[i].col, hash_table[i].value);
        }
    }
}

int main() {
    run_test();
    return 0;
}