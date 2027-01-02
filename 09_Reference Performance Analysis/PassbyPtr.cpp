//pass by pointers

#include <iostream>

struct Buffer {
    int data[5];
};

void processByPointer(Buffer* buf)
{
    std::cout << "[processByPointer]\n";

    // Mandatory null check ---> this check is not at all required if we use pass by Reference method
    // In case of using pointer there is a chance of passing an invalid address or nullptr which will lead to crash, hence the sanity check!
    // Performance wise better than pass-by-value and similar to pass-by-reference.
    if (buf == nullptr) {
        std::cout << "  ERROR: buf is null!\n";
        return;
    }

    std::cout << "  Address stored in buf : " << buf << '\n';
    std::cout << "  Address of buf->data[0]: " << &buf->data[0] << '\n';

    buf->data[0] = 55;
}

int main()
{
    Buffer b = {{1, 2, 3, 4, 5}};

    std::cout<<"[main]\n";
    std::cout<<"  Address of b : " << &b <<"\n";
    std::cout<<"  Address of b.data[0] : " << &b.data[0] <<"\n";

    processByPointer(&b);
    std::cout << "After processByPointer: " << b.data[0] << '\n';

    // Demonstrate null case
    processByPointer(nullptr);

    return 0;
}