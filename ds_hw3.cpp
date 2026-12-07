#include<iostream>
#include<string>
using namespace std;
int freq[95] = {0}; // ASCII 32–126

struct Node {
    int freq;
    int minAscii;
    int l, r;
};
class huffmanTree {
    private:
        Node* nodes;
    
        int takeMin(int ord[], int& cnt) {
            int pos = 0;
    
            for (int i = 1; i < cnt; i++) {
                const Node& cur = nodes[ord[i]];
                const Node& best = nodes[ord[pos]];
    
                if (cur.freq < best.freq ||
                    (cur.freq == best.freq && cur.minAscii < best.minAscii)) {
                    pos = i;
                }
            }
    
            int idx = ord[pos];
            ord[pos] = ord[cnt - 1];
            cnt--;
            return idx;
        }
    
    public:
        huffmanTree(Node* nodes) {
            this->nodes = nodes;
        }
        void decode(int root, const string& B) const {
            int idx = root;
        
            for (char bit : B) {
                if (bit == '0') {
                    idx = nodes[idx].l;
                } else {
                    idx = nodes[idx].r;
                }
        
                if (nodes[idx].l == -1) {
                    cout << static_cast<char>(nodes[idx].minAscii);
                    idx = root;
                }
            }
        }
        void buildCode(int idx, const string& path, string code[]) const {
            const Node& cur = nodes[idx];
        
            if (cur.l == -1) {
                code[cur.minAscii - 32] = path;
                return;
            }
        
            buildCode(cur.l, path + '0', code);
            buildCode(cur.r, path + '1', code);
        }
        int calculateWPL(int idx, int depth) const {
            const Node& cur = nodes[idx];
        
            if (cur.l == -1) {
                return cur.freq * depth;
            }
        
            return calculateWPL(cur.l, depth + 1)
                 + calculateWPL(cur.r, depth + 1);
        }
        int construct(const int freq[]) {
            int ord[95];
            int n = 0, cnt = 0;
    
            // 為 T 裡每個出現過的字元建立葉節點。
            for (int i = 0; i < 95; i++) {
                if (freq[i] > 0) {
                    nodes[n] = {freq[i], i + 32, -1, -1};
                    ord[cnt++] = n++;
                }
            }
    
            // 每輪取出兩棵子樹，合併後把新根放回 ord。
            while (cnt > 1) {
                int l = takeMin(ord, cnt);
                int r = takeMin(ord, cnt);
    
                int minAscii = nodes[l].minAscii;
                if (nodes[r].minAscii < minAscii) {
                    minAscii = nodes[r].minAscii;
                }
    
                nodes[n] = {nodes[l].freq + nodes[r].freq, minAscii, l, r};
                ord[cnt++] = n++;
            }
    
            return ord[0];
        }
    };

void calculateT(const string& T, int freq[]) {
    for (char c : T) {
        freq[c - 32]++;
    }
}



int main() {
    string T, S, B;
    getline(cin, T);   
    getline(cin, S);
    getline(cin, B);
    Node nodes[2 * 95 - 1];
    calculateT(T, freq);

    huffmanTree tree(nodes);
    int root = tree.construct(freq);
    cout << tree.calculateWPL(root, 0) << endl;
    string code[95];
    tree.buildCode(root, "", code);

    for (char c : S) {
        cout << code[c - 32];
    }
    cout << '\n';
    tree.decode(root, B);
    cout << '\n';
}
