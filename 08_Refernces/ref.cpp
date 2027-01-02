int var = 10;      // x is an lvalue
int& ref = var;

/* 
    Modern g++ compiler optimizes ref to .rodata and nm utility marks it as 'R'
    This is the manual way of bypassing compiler optimization and keep ref in .data
    section
*/
// int& ref __attribute__((section(".data"))) = var;


void update(int& x)
{
    x = 20;
}

int main()
{
    int a = 10;
    // Demonstration on how local refs simply alias assembly level
    // Unlike global and static references which are treated as hidden pointers (relocatable read-only in nature) 
    int& local_ref = a; // no symbol generated in the symbold table

    update(a);
}

