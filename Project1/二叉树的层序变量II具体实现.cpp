#include <iostream>
using namespace std;
#include <queue>
#include <string>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    // 1. 第一个构造函数：默认构造
    /*
    作用：无参创建节点。
    细节：当你不给任何参数直接创建一个节点时（例如 TreeNode node;），它会被调用。
    初始化逻辑：
    val(0)：将节点的数值默认设为 0。
    left(nullptr)：将左子节点指针设为 空（表示没有左孩子）。
    right(nullptr)：将右子节点指针设为 空（表示没有右孩子）。
    场景：适用于先创建节点，稍后再填充数值和子节点的情况。
    */
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    // 2. 第二个构造函数：有参构造
    /*
    作用：只指定数值创建节点。
    细节：当你只需要传入一个数值来创建节点时（例如 TreeNode node(10);），它会被调用。
    初始化逻辑：
    val(x)：将传入的参数 x 赋值给节点的数值。
    left(nullptr) / right(nullptr)：默认左右子节点都为空。
    场景：这是最常用的方式，通常创建节点时只需要知道它的值，子节点暂时为空。
    */
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    // 3. 第三个构造函数：全参构造
    /*
    作用：指定数值和左右子节点创建节点。
    细节：当你创建节点的同时，就知道它左右孩子是谁时（例如 TreeNode node(10, leftChild, rightChild);），它会被调用。
    初始化逻辑：
    val(x)：将传入的数值赋给节点。
    left(left)：将传入的 left 指针赋给节点的左指针。
    right(right)：将传入的 right 指针赋给节点的右指针。
    场景：在递归构建复杂树结构或反序列化时非常有用。
    */
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
    /*
    总结：为什么要有这三段？
    这种写法利用了 C++ 的函数重载（Overloading）特性。
    这就像是一个工具包提供了三种工具：
    空扳手：给你一个默认清零的节点。
    带数值的扳手：给你一个带数字但没孩子的节点（最常用）。
    全功能扳手：给你一个带数字且连好左右孩子的完整节点。
    这样做的好处是灵活。调用者可以根据手头有的数据（是只有数字，还是连左右孩子都有），选择最合适的“模具”来生成树节点，而不需要写重复的初始化代码。
    */
};

// 辅助函数：根据 vector 构建二叉树
TreeNode* constructTree(const vector<int>& nodes) {
    if (nodes.empty() || nodes[0] == NULL) return nullptr;

    TreeNode* root = new TreeNode(nodes[0]);
    queue<TreeNode*> q;
    q.push(root);

    int i = 1;
    while (!q.empty() && i < nodes.size()) {
        TreeNode* node = q.front();
        q.pop();

        // 处理左子节点
        if (i < nodes.size() && nodes[i] != NULL) {
            node->left = new TreeNode(nodes[i]);
            q.push(node->left);
        }
        i++;

        // 处理右子节点
        if (i < nodes.size() && nodes[i] != NULL) {
            node->right = new TreeNode(nodes[i]);
            q.push(node->right);
        }
        i++;
    }

    return root;
}

// 辅助函数：打印二维向量（用于查看结果）
void printResult(const vector<vector<int>>& result) {
    cout << "[";
    for (int i = 0; i < result.size(); ++i) {
        cout << "[";
        for (int j = 0; j < result[i].size(); ++j) {
            cout << result[i][j] << (j == result[i].size() - 1 ? "" : ",");
        }
        cout << "]" << (i == result.size() - 1 ? "" : ",");
    }
    cout << "]" << endl;
}

class Solution {
public:
    vector<vector<int>> levelOrderBottom(TreeNode* root) {
        queue<TreeNode*> que;
        if (root != NULL) que.push(root);
        vector<vector<int>> result;
        while (!que.empty()) {
            int size = que.size();
            vector<int> sec;
            for (int i = 0; i < size; i++) {
                TreeNode* cur = que.front();
                que.pop();
                sec.push_back(cur->val);
                if (cur->left) que.push(cur->left);
                if (cur->right) que.push(cur->right);
            }
            result.push_back(sec);
        }
        int low = 0;
        int high = result.size() - 1;
        vector<int> temp;
        while (low != high) {
            temp = result[low];
            result[low] = result[high];
            result[high] = temp;
            high--;
            low++;
        }
        return result;
    }
};

int main() {
    vector<int> input = { 3, 9, 20, NULL, NULL, 15, 7 };
    // 3. 构建二叉树实例
    TreeNode* root = constructTree(input);

    // 4. 调用你的函数
    Solution sol;
    vector<vector<int>> result = sol.levelOrderBottom(root);

    // 5. 输出结果
    cout << "层序遍历结果为: " << endl;
    printResult(result);
}