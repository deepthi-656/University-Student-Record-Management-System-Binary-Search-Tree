/*
 * University Student Record Management System
 * BST vs Hash Table - Complete Console Visualizer (C)
 *
 * Every Insert / Search / Delete runs on BOTH a Binary Search Tree and a
 * Hash Table (separate chaining, h = roll % m) and reports the steps used.
 *
 * Compile:  gcc bst_visualizer.c -o visualizer
 * Run:      ./visualizer        (Windows: visualizer.exe)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- data structures ---------- */
typedef struct Student {
    int roll;
    char name[50];
    char course[30];
    float marks;
    struct Student *left, *right;
} Student;

typedef struct HNode {
    int roll;
    char name[50];
    char course[30];
    float marks;
    struct HNode *next;
} HNode;

static Student *root = NULL;
static int count = 0;
static HNode **table = NULL;
static int M = 7;

/* ---------- input helpers ---------- */
static int readInt(const char *p, int *v) {
    char b[64];
    printf("%s", p);
    if (!fgets(b, sizeof b, stdin)) return -1;
    return sscanf(b, "%d", v) == 1 ? 1 : 0;
}
static int readFloat(const char *p, float *v) {
    char b[64];
    printf("%s", p);
    if (!fgets(b, sizeof b, stdin)) return -1;
    return sscanf(b, "%f", v) == 1 ? 1 : 0;
}
static void readStr(const char *p, char *buf, int size, const char *def) {
    printf("%s", p);
    if (!fgets(buf, size, stdin)) { strcpy(buf, def); return; }
    buf[strcspn(buf, "\n")] = 0;
    if (buf[0] == 0) strcpy(buf, def);
}

/* ---------- BST ---------- */
static Student *newNode(int roll, const char *n, const char *c, float m) {
    Student *s = (Student *)malloc(sizeof(Student));
    s->roll = roll;
    strncpy(s->name, n, 49);   s->name[49] = 0;
    strncpy(s->course, c, 29); s->course[29] = 0;
    s->marks = m;
    s->left = s->right = NULL;
    return s;
}

/* returns 1 if inserted, 0 if duplicate; *steps = comparisons made */
static int bstInsert(Student **rt, Student *node, int *steps) {
    Student **cur = rt;
    *steps = 0;
    while (*cur) {
        (*steps)++;
        if (node->roll == (*cur)->roll) return 0;
        cur = node->roll < (*cur)->roll ? &(*cur)->left : &(*cur)->right;
    }
    *cur = node;
    return 1;
}

static Student *bstSearch(int roll, int *steps) {
    Student *c = root;
    *steps = 0;
    while (c) {
        (*steps)++;
        if (roll == c->roll) return c;
        c = roll < c->roll ? c->left : c->right;
    }
    return NULL;
}

static Student *findMin(Student *n) {
    while (n && n->left) n = n->left;
    return n;
}

static Student *bstDelete(Student *n, int roll) {
    if (!n) return NULL;
    if (roll < n->roll) n->left = bstDelete(n->left, roll);
    else if (roll > n->roll) n->right = bstDelete(n->right, roll);
    else {
        if (!n->left)  { Student *t = n->right; free(n); return t; }
        if (!n->right) { Student *t = n->left;  free(n); return t; }
        Student *s = findMin(n->right);           /* inorder successor */
        n->roll = s->roll;
        strcpy(n->name, s->name);
        strcpy(n->course, s->course);
        n->marks = s->marks;
        n->right = bstDelete(n->right, s->roll);
    }
    return n;
}

static int height(Student *n) {
    if (!n) return 0;
    int l = height(n->left), r = height(n->right);
    return 1 + (l > r ? l : r);
}

static void inorder(Student *n) {
    if (!n) return;
    inorder(n->left);
    printf("  %-6d %-15s %-8s %6.2f\n", n->roll, n->name, n->course, n->marks);
    inorder(n->right);
}
static void preorder(Student *n)  { if (n) { printf("%d ", n->roll); preorder(n->left); preorder(n->right); } }
static void postorder(Student *n) { if (n) { postorder(n->left); postorder(n->right); printf("%d ", n->roll); } }

static void freeTree(Student *n) {
    if (n) { freeTree(n->left); freeTree(n->right); free(n); }
}

/* sideways tree: right subtree on top, root at the left margin */
static void printTree(Student *n, int depth) {
    if (!n) return;
    printTree(n->right, depth + 1);
    printf("%*s%s%d\n", depth * 6, "", depth ? "/-- " : "", n->roll);
    printTree(n->left, depth + 1);
}

/* rebuild as a balanced tree by relinking the existing nodes */
static void collect(Student *n, Student **arr, int *i) {
    if (!n) return;
    collect(n->left, arr, i);
    arr[(*i)++] = n;
    collect(n->right, arr, i);
}
static Student *build(Student **a, int lo, int hi) {
    if (lo > hi) return NULL;
    int mid = (lo + hi) / 2;
    a[mid]->left = build(a, lo, mid - 1);
    a[mid]->right = build(a, mid + 1, hi);
    return a[mid];
}
static void rebalance(void) {
    if (!count) return;
    Student **a = (Student **)malloc(count * sizeof(Student *));
    int i = 0;
    collect(root, a, &i);
    root = build(a, 0, count - 1);
    free(a);
}

/* ---------- Hash table (chaining) ---------- */
static int hashFn(int roll) { return roll % M; }

static void hashInit(int m) {
    M = m;
    table = (HNode **)calloc(M, sizeof(HNode *));
}
static void hashFree(void) {
    for (int i = 0; i < M; i++) {
        HNode *c = table[i];
        while (c) { HNode *t = c->next; free(c); c = t; }
    }
    free(table);
    table = NULL;
}
static int hashInsert(int roll, const char *n, const char *c, float m, int *probes) {
    int idx = hashFn(roll);
    *probes = 0;
    HNode *cur = table[idx], *last = NULL;
    while (cur) {
        (*probes)++;
        if (cur->roll == roll) return 0;
        last = cur;
        cur = cur->next;
    }
    HNode *h = (HNode *)malloc(sizeof(HNode));
    h->roll = roll;
    strncpy(h->name, n, 49);   h->name[49] = 0;
    strncpy(h->course, c, 29); h->course[29] = 0;
    h->marks = m;
    h->next = NULL;
    if (last) last->next = h; else table[idx] = h;
    (*probes)++;
    return 1;
}
static HNode *hashSearch(int roll, int *probes) {
    HNode *c = table[hashFn(roll)];
    *probes = 0;
    while (c) {
        (*probes)++;
        if (c->roll == roll) return c;
        c = c->next;
    }
    if (*probes == 0) *probes = 1;   /* the empty-bucket check */
    return NULL;
}
static void hashDelete(int roll) {
    HNode **cur = &table[hashFn(roll)];
    while (*cur) {
        if ((*cur)->roll == roll) { HNode *t = *cur; *cur = t->next; free(t); return; }
        cur = &(*cur)->next;
    }
}
static int longestChain(void) {
    int mx = 0;
    for (int i = 0; i < M; i++) {
        int c = 0;
        for (HNode *h = table[i]; h; h = h->next) c++;
        if (c > mx) mx = c;
    }
    return mx;
}
static void printHash(void) {
    printf("\nHash table (m = %d, h = roll %% m)\n", M);
    for (int i = 0; i < M; i++) {
        printf("  [%d] ", i);
        for (HNode *h = table[i]; h; h = h->next) printf("-> %d ", h->roll);
        printf("\n");
    }
    printf("  Records: %d | Load factor: %.2f | Longest chain: %d\n",
           count, (double)count / M, longestChain());
}

/* ---------- combined operations ---------- */
static void addRecord(int roll, const char *n, const char *c, float m, int verbose) {
    int bs, hs;
    Student *node = newNode(roll, n, c, m);
    if (!bstInsert(&root, node, &bs)) {
        free(node);
        if (verbose) printf("Roll %d already exists. Duplicate rejected.\n", roll);
        return;
    }
    hashInsert(roll, n, c, m, &hs);
    count++;
    if (verbose)
        printf("Inserted %d. BST: %d comparison(s) | Hash: %d probe(s) in bucket [%d]\n",
               roll, bs, hs, hashFn(roll));
}

static void clearAll(void) {
    freeTree(root);
    root = NULL;
    count = 0;
    int m = M;
    hashFree();
    hashInit(m);
}

static void doInsert(void) {
    int roll, ok;
    float marks;
    char name[50], course[30];
    if (readInt("Roll number: ", &roll) != 1 || roll <= 0) { printf("Invalid roll number.\n"); return; }
    readStr("Name: ", name, sizeof name, "Student");
    readStr("Course: ", course, sizeof course, "MCA");
    ok = readFloat("Marks: ", &marks);
    if (ok != 1) marks = 0;
    addRecord(roll, name, course, marks, 1);
}

static void doSearch(void) {
    int roll, bs, hs;
    if (readInt("Roll number to search: ", &roll) != 1) { printf("Invalid roll number.\n"); return; }
    Student *s = bstSearch(roll, &bs);
    HNode *h = hashSearch(roll, &hs);
    if (s) printf("Found: %s | %s | %.2f\n", s->name, s->course, s->marks);
    else   printf("Roll %d not found.\n", roll);
    printf("BST: %d comparison(s) | Hash: %d probe(s)\n", bs, hs);
    (void)h;
}

static void doDelete(void) {
    int roll, bs;
    if (readInt("Roll number to delete: ", &roll) != 1) { printf("Invalid roll number.\n"); return; }
    if (!bstSearch(roll, &bs)) { printf("Roll %d not found. Nothing deleted.\n", roll); return; }
    root = bstDelete(root, roll);
    hashDelete(roll);
    count--;
    printf("Deleted %d (located in %d BST comparison(s)).\n", roll, bs);
}

static void showTree(void) {
    if (!root) { printf("Tree is empty.\n"); return; }
    int h = height(root), best = 0;
    for (int n = count; n > 0; n /= 2) best++;
    printf("\nBST (root at left, right subtree on top)\n\n");
    printTree(root, 0);
    printf("\nNodes: %d | Height: %d | Best possible height: %d%s\n",
           count, h, best, h > best + 1 ? " | SKEWED (worst case O(n))" : "");
}

static void showRecords(void) {
    if (!root) { printf("No records.\n"); return; }
    printf("\nRecords in ascending roll order (BST inorder)\n");
    printf("  %-6s %-15s %-8s %6s\n", "Roll", "Name", "Course", "Marks");
    inorder(root);
    double lg = 0;
    for (int n = count; n > 1; n /= 2) lg++;
    printf("Sorted output cost: BST = %d visits (O(n)); Hash = about n*log2(n) = %.0f comparisons (O(n log n))\n",
           count, count * lg);
}

static void showOrders(void) {
    printf("Preorder : "); preorder(root);  printf("\n");
    printf("Postorder: "); postorder(root); printf("\n");
}

static void loadSample(void) {
    clearAll();
    int r[7] = {50, 30, 70, 20, 40, 60, 80};
    const char *n[7] = {"Rahul", "Asha", "Kiran", "Meera", "Ravi", "Sana", "Dev"};
    const char *c[7] = {"MCA", "MCA", "BCA", "BCA", "MCA", "MBA", "MBA"};
    float m[7] = {85, 78, 91, 66, 72, 88, 59};
    for (int i = 0; i < 7; i++) addRecord(r[i], n[i], c[i], m[i], 0);
    printf("Loaded balanced sample (7 records).\n");
}

static void loadSequential(void) {
    char name[50];
    clearAll();
    for (int i = 1; i <= 7; i++) {
        sprintf(name, "Student %d", i);
        addRecord(i, name, "MCA", 50 + i * 5, 0);
    }
    printf("Sequential rolls 1..7 loaded: BST height = %d (a chain, worst case O(n)).\n", height(root));
}

static void changeBuckets(void) {
    int m;
    if (readInt("New bucket count m (3-101): ", &m) != 1 || m < 3 || m > 101) { printf("Invalid.\n"); return; }
    Student **a = (Student **)malloc((count + 1) * sizeof(Student *));
    int i = 0;
    collect(root, a, &i);
    hashFree();
    hashInit(m);
    for (int k = 0; k < i; k++) {
        int hs;
        hashInsert(a[k]->roll, a[k]->name, a[k]->course, a[k]->marks, &hs);
    }
    free(a);
    printf("Hash table rebuilt with m = %d.\n", M);
}

/* ---------- benchmark ---------- */
static void shuffle(int *a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1), t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}

static void runScenario(const char *label, int *keys, int n) {
    Student *rt = NULL;
    long sumDepth = 0;
    int maxH = 0;
    int *bucket = (int *)calloc(n, sizeof(int));
    long probes = 0;
    int longest = 0;
    for (int i = 0; i < n; i++) {
        Student *nd = newNode(keys[i], "", "", 0);
        int st;
        bstInsert(&rt, nd, &st);
        st++;                       /* depth of the new node (levels visited) */
        sumDepth += st;
        if (st > maxH) maxH = st;
        int b = keys[i] % n;
        bucket[b]++;
        probes += bucket[b];
        if (bucket[b] > longest) longest = bucket[b];
    }
    printf("  %-34s %10.1f %10d %10.1f %10d\n", label,
           (double)sumDepth / n, maxH, (double)probes / n, longest);
    freeTree(rt);
    free(bucket);
}

static void benchmark(void) {
    int n;
    if (readInt("Number of records n (10-2000): ", &n) != 1 || n < 10 || n > 2000) { printf("Invalid n.\n"); return; }
    int *a = (int *)malloc(n * sizeof(int));
    printf("\n  %-34s %10s %10s %10s %10s\n", "Scenario (hash m = n)",
           "BST steps", "BST height", "Hash probe", "Longest ch");
    for (int i = 0; i < n; i++) a[i] = (i + 1) * 7 + rand() % 7;
    shuffle(a, n);
    runScenario("A: random rolls", a, n);
    for (int i = 0; i < n; i++) a[i] = i + 1;
    runScenario("B: sequential rolls 1..n", a, n);
    for (int i = 0; i < n; i++) a[i] = (i + 1) * n;
    shuffle(a, n);
    runScenario("C: colliding rolls (multiples of m)", a, n);
    printf("\n  Averages are for successful search. B skews the BST; C piles all keys into one chain.\n");
    free(a);
}

/* ---------- Big-O tables ---------- */
static void bigO(void) {
    printf("\nTIME COMPLEXITY (Big-O)\n");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n",
           "Operation", "BST best", "BST avg", "BST worst", "Hash best", "Hash avg", "Hash worst");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n", "Search",         "O(1)", "O(log n)", "O(n)", "O(1)", "O(1)", "O(n)");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n", "Insert",         "O(1)", "O(log n)", "O(n)", "O(1)", "O(1)", "O(n)");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n", "Delete",         "O(1)", "O(log n)", "O(n)", "O(1)", "O(1)", "O(n)");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n", "Sorted display", "O(n)", "O(n)", "O(n)", "O(nlogn)", "O(nlogn)", "O(nlogn)");
    printf("%-16s %-9s %-11s %-9s %-9s %-9s %-9s\n", "Range query",    "O(logn+k)", "O(logn+k)", "O(n)", "O(n)", "O(n)", "O(n)");
    printf("\nSPACE COMPLEXITY (Big-O)\n");
    printf("  BST            : O(n)      two child pointers per node; recursion stack O(h)\n");
    printf("  Hash (chaining): O(n + m)  bucket array + one next pointer per record\n");
    printf("\nRECOMMENDATION\n");
    printf("  Use a BST, ideally self-balancing (AVL / Red-Black): sorted display and range\n");
    printf("  queries are required, and balancing guarantees O(log n) in the worst case.\n");
}

/* ---------- menu ---------- */
static void menu(void) {
    printf("\n===== STUDENT RECORDS: BST vs HASH TABLE =====\n");
    printf(" 1. Insert           8. Load sample (balanced)\n");
    printf(" 2. Search           9. Sequential demo (BST worst case)\n");
    printf(" 3. Delete          10. Rebalance BST\n");
    printf(" 4. Show BST tree   11. Benchmark (measured steps)\n");
    printf(" 5. Records (sorted)12. Big-O time and space tables\n");
    printf(" 6. Pre/Postorder   13. Change hash buckets\n");
    printf(" 7. Show hash table  0. Exit\n");
}

int main(void) {
    int ch;
    srand((unsigned)time(NULL));
    hashInit(7);
    for (;;) {
        menu();
        int r = readInt("Enter choice: ", &ch);
        if (r == -1) break;
        if (r == 0) { printf("Invalid choice.\n"); continue; }
        if (ch == 0) break;
        switch (ch) {
            case 1:  doInsert(); break;
            case 2:  doSearch(); break;
            case 3:  doDelete(); break;
            case 4:  showTree(); break;
            case 5:  showRecords(); break;
            case 6:  showOrders(); break;
            case 7:  printHash(); break;
            case 8:  loadSample(); break;
            case 9:  loadSequential(); break;
            case 10: rebalance(); printf("Rebalanced. Height = %d\n", height(root)); break;
            case 11: benchmark(); break;
            case 12: bigO(); break;
            case 13: changeBuckets(); break;
            default: printf("Invalid choice.\n");
        }
    }
    freeTree(root);
    hashFree();
    printf("Goodbye.\n");
    return 0;
}
