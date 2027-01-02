#ifndef UTILS_H
#define UTILS_H

/*
    [NOTE:]
    Because there is inline keyword used in the symbol tables of file1.o and file2.o the definition of add gets imported as
    a 'weak' symbol (marked as W). Hence when user compiles and links them together using:

    $ g++ file1.o file2.o
     
    //OR

    $ g++ file1.cpp file2.cpp

    linker sees two definition of add() symbol (name mangled as _Z3addii) but because both are marked as weak symbols in their respective object files (file1.o and file2.o)
    linker is free to drop one of them and include exactly one version, as can be seen in below objdump output of final executable:

    $ objdump -S a.out
    ...
        0000000000401116 <_Z2f1v>: // --------------------> definition of f1()
        401116:       55                      push   %rbp
        401117:       48 89 e5                mov    %rsp,%rbp
        40111a:       be 02 00 00 00          mov    $0x2,%esi
        40111f:       bf 01 00 00 00          mov    $0x1,%edi
        401124:       e8 12 00 00 00          call   40113b <_Z3addii>
        401129:       5d                      pop    %rbp
        40112a:       c3                      ret

        000000000040112b <main>:
        40112b:       55                      push   %rbp
        40112c:       48 89 e5                mov    %rsp,%rbp
        40112f:       e8 e2 ff ff ff          call   401116 <_Z2f1v>
        401134:       b8 00 00 00 00          mov    $0x0,%eax
        401139:       5d                      pop    %rbp
        40113a:       c3                      ret

        000000000040113b <_Z3addii>: // --------------------> definition of add()
        40113b:       55                      push   %rbp
        40113c:       48 89 e5                mov    %rsp,%rbp
        40113f:       89 7d fc                mov    %edi,-0x4(%rbp)
        401142:       89 75 f8                mov    %esi,-0x8(%rbp)
        401145:       8b 55 fc                mov    -0x4(%rbp),%edx
        401148:       8b 45 f8                mov    -0x8(%rbp),%eax
        40114b:       01 d0                   add    %edx,%eax
        40114d:       5d                      pop    %rbp
        40114e:       c3                      ret

        000000000040114f <_Z2f2v>: // --------------------> definition of f2()
        40114f:       55                      push   %rbp
        401150:       48 89 e5                mov    %rsp,%rbp
        401153:       be 04 00 00 00          mov    $0x4,%esi
        401158:       bf 03 00 00 00          mov    $0x3,%edi
        40115d:       e8 d9 ff ff ff          call   40113b <_Z3addii>
        401162:       5d                      pop    %rbp
        401163:       c3                      ret
    ...

    Tldr; Inline lets you bypass ODR (one definition rule).

    In the same fashion if you remove 'inline' and then try to compile file1.cpp and file2.cpp together although neighter of them call s each other
    but because file1.cpp has main() in it - symbols from both the object files needs to be reolved and merged by the linker - during this process
    linker detects two separate definition of add() marked as "strong symbol" being imported from file1.o and file2.o so it cant simply disard one - 
    hence throwing the following error:

    ***
    
    slok@eli:~/learn/Cpp_OOPS_underthehood/10_Inline$ g++ file1.cpp file2.cpp
    /usr/bin/ld.bfd: /tmp/ccC3SudA.o: in function `add(int, int)':
    file2.cpp:(.text+0x0): multiple definition of `add(int, int)'; /tmp/ccyFxTdF.o:file1.cpp:(.text+0x0): first defined here
    collect2: error: ld returned 1 exit status

    ***
*/

inline int add(int a, int b)   // Add and Remove inline to verify the effect
{
    return a + b;
}

#endif

