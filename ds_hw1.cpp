#include <iostream>
using namespace std;

struct bitree {
    int val;
    bitree *left, *right;
};

bool first;
void out(int v) {
    if (!first) cout << " ";
    cout << v;
    first = false;
}

void mergeSort(int *ord, int *tmp, int *a, int l, int r) {
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    mergeSort(ord, tmp, a, l, m);
    mergeSort(ord, tmp, a, m, r);
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[ord[i]] < a[ord[j]]) tmp[k++] = ord[i++];
        else                       tmp[k++] = ord[j++];
    }
    while (i < m) tmp[k++] = ord[i++];
    while (j < r) tmp[k++] = ord[j++];
    for (k = l; k < r; k++) ord[k] = tmp[k];
}

void preorder(bitree *root, int n) {
    bitree **st = new bitree*[n + 1];
    int top = 0;
    if (root) st[top++] = root;
    while (top > 0) {
        bitree *cur = st[--top];
        out(cur->val);
        if (cur->right) st[top++] = cur->right;
        if (cur->left)  st[top++] = cur->left;
    }
    delete[] st;
}

void inorder(bitree *root, int n) {
    bitree **st = new bitree*[n + 1];
    int top = 0;
    bitree *cur = root;
    while (cur != NULL || top > 0) {
        while (cur != NULL) { st[top++] = cur; cur = cur->left; }
        cur = st[--top];
        out(cur->val);
        cur = cur->right;
    }
    delete[] st;
}

void postorder(bitree *root, int n) {
    bitree **st = new bitree*[n + 1];
    bitree **res = new bitree*[n + 1];
    int top = 0, cnt = 0;
    if (root) st[top++] = root;
    while (top > 0) {
        bitree *cur = st[--top];
        res[cnt++] = cur;
        if (cur->left)  st[top++] = cur->left;
        if (cur->right) st[top++] = cur->right;
    }
    for (int i = cnt - 1; i >= 0; i--) out(res[i]->val);
    delete[] st;
    delete[] res;
}

void levelorder(bitree *root, int n) {
    if (root == NULL) return;
    bitree **q = new bitree*[n + 1];
    int front = 0, rear = 0;
    q[rear++] = root;
    while (front < rear) {
        bitree *cur = q[front++];
        out(cur->val);
        if (cur->left)  q[rear++] = cur->left;
        if (cur->right) q[rear++] = cur->right;
    }
    delete[] q;
}

void find(bitree *root, int data) {
    bitree *cur = root;
    while (cur != NULL) {
        out(cur->val);
        if (cur->val == data) return;
        cur = (data < cur->val) ? cur->left : cur->right;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    int *a = new int[n];
    for (int i = 0; i < n; i++) cin >> a[i];
    int room;
    cin >> room;

    // 排序:ord[r] = 排序後第 r 小的元素的輸入位置(插入時間)
    int *ord = new int[n];
    int *tmp = new int[n];
    int *rk  = new int[n];   // rk[i] = 第 i 個插入的元素的名次
    for (int i = 0; i < n; i++) ord[i] = i;
    mergeSort(ord, tmp, a, 0, n);
    for (int r = 0; r < n; r++) rk[ord[r]] = r;

    // 以名次為索引的雙向鏈結串列
    int *prv = new int[n];
    int *nxt = new int[n];
    for (int r = 0; r < n; r++) { prv[r] = r - 1; nxt[r] = r + 1; }

    // 節點陣列,下標 = 插入時間
    bitree *nd = new bitree[n];
    for (int i = 0; i < n; i++) {
        nd[i].val = a[i];
        nd[i].left = NULL;
        nd[i].right = NULL;
    }

    // 倒著處理,決定每個節點的父節點
    for (int i = n - 1; i >= 1; i--) {
        int r = rk[i];
        int p = prv[r], s = nxt[r];
        int pi = (p >= 0) ? ord[p] : -1;
        int si = (s < n)  ? ord[s] : -1;
        if (pi > si) nd[pi].right = &nd[i];
        else         nd[si].left  = &nd[i];
        if (p >= 0) nxt[p] = s;
        if (s < n)  prv[s] = p;
    }

    bitree *root = &nd[0];

    first = true; preorder(root, n);   cout << "\n";
    first = true; inorder(root, n);    cout << "\n";
    first = true; postorder(root, n);  cout << "\n";
    first = true; levelorder(root, n); cout << "\n";
    first = true; find(root, room);    cout << "\n";

    return 0;
}