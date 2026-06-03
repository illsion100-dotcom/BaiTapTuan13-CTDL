#include <iostream>

using namespace std;

// === KHAI BÁO CẤU TRÚC DỮ LIỆU CÂY BST ===
struct Node {
    int namSinh;      // Đề bài yêu cầu quản lý năm sinh sinh viên
    Node* pLeft;      // Con trỏ sang cây con bên trái
    Node* pRight;     // Con trỏ sang cây con bên phải
};

// Bước 1: Khởi tạo cây ban đầu rỗng (cô giáo yêu cầu initial_BST)
Node* initial_BST() {
    return NULL;
}

// Bước 2: Thêm nút vào cây (cô giáo yêu cầu add_node_BST)
// Quy tắc trên bảng của cô: Trái <=, Phải >
Node* add_node_BST(Node* root, int value) {
    // Nếu cây chưa có gì thì tạo luôn nút gốc mới
    if (root == NULL) {
        Node* p = new Node();
        p->namSinh = value;
        p->pLeft = NULL;
        p->pRight = NULL;
        return p;
    }

    // So sánh để rẽ nhánh theo đúng đề bài trên bảng
    if (value <= root->namSinh) {
        // Nhỏ hơn hoặc bằng thì chui sang bên trái
        root->pLeft = add_node_BST(root->pLeft, value);
    } else {
        // Lớn hơn thì chui sang bên phải
        root->pRight = add_node_BST(root->pRight, value);
    }
    return root;
}

// Bước 3: Tìm kiếm giá trị trên cây (cô giáo yêu cầu Search_BST)
bool search_BST(Node* root, int target) {
    // Trường hợp 1: Duyệt hết cây hoặc cây rỗng mà không thấy
    if (root == NULL) {
        return false;
    }

    // Trường hợp 2: Trúng tim đen, tìm thấy luôn tại nút hiện tại
    if (root->namSinh == target) {
        return true;
    }

    // Trường hợp 3: Chưa thấy thì phải rẽ nhánh để tìm tiếp
    if (target <= root->namSinh) {
        return search_BST(root->pLeft, target); // Tìm tiếp bên trái
    } else {
        return search_BST(root->pRight, target); // Tìm tiếp bên phải
    }
}

// Hàm phụ: Duyệt LNR để xuất ra danh sách xem cây nhận dữ liệu đúng không
void duyet_LNR(Node* root) {
    if (root != NULL) {
        duyet_LNR(root->pLeft);
        cout << root->namSinh << " ";
        duyet_LNR(root->pRight);
    }
}

// === HÀM MAIN CHẠY CHƯƠNG TRÌNH ===
int main() {
    // 1. Khởi tạo cây ban đầu
    Node* myTree = initial_BST();

    // 2. Dãy số ví dụ cô giáo cho trên bảng
    int mangNamSinh[] = {2001, 2002, 2006, 2007, 2003, 2004, 2005, 2001, 1999, 2004};
    int soLuong = sizeof(mangNamSinh) / sizeof(mangNamSinh[0]);

    cout << "=== TIEN HANH NAP DU LIEU VAO CAY BST ===" << endl;
    for (int i = 0; i < soLuong; i++) {
        myTree = add_node_BST(myTree, mangNamSinh[i]);
    }

    // In thử ra màn hình xem cây hoạt động đúng không
    cout << "Danh sach nam sinh sau khi duyet LNR (da sap xep): ";
    duyet_LNR(myTree);
    cout << "\n\n";

    // 3. Thực hiện yêu cầu bài toán: Tìm sinh viên sinh năm 2004
    int namCanTim = 2004;
    cout << "=== THUC HIEN TIM KIEM SINH VIEN ===" << endl;
    cout << "Dang tim sinh vien co nam sinh: " << namCanTim << "..." << endl;

    if (search_BST(myTree, namCanTim)) {
        cout << "=> KET QUA: Tim thay sinh vien sinh nam " << namCanTim << " trong he thong!" << endl;
    } else {
        cout << "=> KET QUA: Khong tim thay sinh vien nao sinh nam " << namCanTim << endl;
    }

    return 0;
}
