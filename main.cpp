#include <iostream>

using namespace std;

// 1. Định nghĩa cấu trúc một nút (Node) của cây BST
struct Node {
    int data;       // Dữ liệu lưu trong nút (ở đây là năm sinh)
    Node* left;     // Con trỏ trỏ tới nút con bên trái
    Node* right;    // Con trỏ trỏ tới nút con bên phải
};

// Hàm B1: Khởi tạo cây nhị phân tìm kiếm trống
Node* initial_BST() {
    return NULL; 
}

// Hàm B2: Thêm một nút vào cây theo đúng quy tắc trên bảng:
// Trái: <= (Nhỏ hơn hoặc bằng)
// Phải: > (Lớn hơn)
Node* add_node_BST(Node* root, int value) {
    // Nếu vị trí hiện tại trống, cấp phát động một nút mới
    if (root == NULL) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    // Áp dụng điều kiện dựa theo hình ảnh đề bài trên bảng
    if (value <= root->data) {
        root->left = add_node_BST(root->left, value); // Đệ quy sang nhánh trái
    } else {
        root->right = add_node_BST(root->right, value); // Đệ quy sang nhánh phải
    }
    return root;
}

// Hàm B3: Tìm kiếm giá trị trong cây BST
// Trả về true nếu tìm thấy, false nếu không tồn tại
bool search_BST(Node* root, int target) {
    // Trường hợp cơ bản: Cây rỗng hoặc đã duyệt hết cây mà không thấy
    if (root == NULL) {
        return false;
    }

    // Nếu tìm thấy giá trị tại nút hiện tại
    if (root->data == target) {
        return true;
    }

    // Duyệt tiếp dựa theo quy tắc nạp dữ liệu (<= đi trái, > đi phải)
    if (target <= root->data) {
        return search_BST(root->left, target);
    } else {
        return search_BST(root->right, target);
    }
}

// Hàm duyệt cây theo thứ tự LNR (In-order) để hiển thị danh sách đã sắp xếp
void print_LNR(Node* root) {
    if (root != NULL) {
        print_LNR(root->left);
        cout << root->data << " ";
        print_LNR(root->right);
    }
}

// Hàm giải phóng bộ nhớ của cây khi kết thúc chương trình
void free_tree(Node* root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        delete root;
    }
}

int main() {
    // Khởi tạo cây nhị phân tìm kiếm
    Node* root = initial_BST();

    // Dãy số năm sinh cho trước từ đề bài trên bảng
    int dataInput[] = {2001, 2002, 2006, 2007, 2003, 2004, 2005, 2001, 1999, 2004};
    int n = sizeof(dataInput) / sizeof(dataInput[0]); // Tính số lượng phần tử trong mảng

    // Nạp lần lượt các phần tử vào cây BST
    for (int i = 0; i < n; i++) {
        root = add_node_BST(root, dataInput[i]);
    }

    // In thử cây ra màn hình theo thứ tự LNR
    cout << "Ket qua duyet cay theo thu tu LNR: ";
    print_LNR(root);
    cout << "\n\n";

    // Bài toán yêu cầu trên bảng: Tìm SV có năm sinh 2004
    int targetYear = 2004;
    cout << "--- Thuc hien tim kiem nam sinh " << targetYear << " ---" << endl;
    
    if (search_BST(root, targetYear)) {
        cout << "=> KET QUA: Tim thay sinh vien sinh nam " << targetYear << " tren cay!" << endl;
    } else {
        cout << "=> KET QUA: Khong tim thay sinh vien sinh nam " << targetYear << endl;
    }

    // Giải phóng bộ nhớ
    free_tree(root);
    return 0;
}
