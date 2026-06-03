#include <iostream>
#include <vector>

using namespace std;

// Định nghĩa cấu trúc một nút trong cây BST
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Bước 1: Khởi tạo cây nhị phân tìm kiếm trống
Node* initial_BST() {
    return nullptr;
}

// Bước 2: Thêm một nút vào cây theo quy tắc trên bảng:
// Bên trái: <= (Nhỏ hơn hoặc bằng)
// Bên phải: > (Lớn hơn)
Node* add_node_BST(Node* root, int value) {
    // Nếu cây trống, tạo nút mới làm gốc
    if (root == nullptr) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    // Áp dụng điều kiện cô giáo ghi trên bảng
    if (value <= root->data) {
        root->left = add_node_BST(root->left, value);
    } else {
        root->right = add_node_BST(root->right, value);
    }
    return root;
}

// Bước 3: Tìm kiếm giá trị trong cây BST
// Trả về true nếu tìm thấy, false nếu không tìm thấy
bool search_BST(Node* root, int target) {
    if (root == nullptr) {
        return false; // Đi hết cây mà không thấy
    }

    if (root->data == target) {
        return true; // Tìm thấy phần tử
    }

    // Đi theo hướng tương ứng với quy tắc nạp dữ liệu ban đầu
    if (target <= root->data) {
        return search_BST(root->left, target);
    } else {
        return search_BST(root->right, target);
    }
}

// Hàm duyệt cây theo thứ tự LNR (In-order) để kiểm tra cấu trúc cây
void print_LNR(Node* root) {
    if (root != nullptr) {
        print_LNR(root->left);
        cout << root->data << " ";
        print_LNR(root->right);
    }
}

int main() {
    // Khởi tạo cây
    Node* root = initial_BST();

    // Dãy số ví dụ của cô giáo trên bảng:
    // {2001, 2002, 2006, 2007, 2003, 2004, 2005, 2001, 1999, 2004}
    vector<int> dataInput = {2001, 2002, 2006, 2007, 2003, 2004, 2005, 2001, 1999, 2004};

    cout << "--- Dang nap du lieu vao cay BST ---" << endl;
    for (int year : dataInput) {
        root = add_node_BST(root, year);
    }

    cout << "Duyet cay theo thu tu In-order (LNR): ";
    print_LNR(root);
    cout << "\n\n";

    // Bài toán yêu cầu: Tìm sinh viên có năm sinh 2004
    int targetYear = 2004;
    cout << "--- Tim kiem sinh vien co nam sinh " << targetYear << " ---" << endl;
    
    if (search_BST(root, targetYear)) {
        cout << "=> KET QUA: Tim thay sinh vien sinh nam " << targetYear << " trong cay BST!" << endl;
    } else {
        cout << "=> KET QUA: Khong tim thay sinh vien sinh nam " << targetYear << endl;
    }

    return 0;
}
