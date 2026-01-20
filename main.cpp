//
//  main.cpp
//  CTCI 2.6 Palindrome
//
//  Created by daniel saghbine on 1/20/26.
//

#include "list.h"

template<class T>
void initializer(List<T> &l);

int main()
{
    cout<<"problem\n-------\n\tImplement a function to check if a linked list is a palindrome.\n\n";
    
    cout<<"input\n-----\n";
    List<char> l;
    srand(int(time(0)));
    
    try
    {
        initializer(l);
        l.show();
        
        cout<<"\n\noutput\n------\n\t";
        cout<<(l.Palindrome() ? "palindrome": "not palindrome");
    } catch(List<char>::Exception)
    {
        cout<<"Exception handled.";
    }
    
    cout<<"\n\nsolution\n--------\n\tAuxiliary space complexity: O(n); time complexity: O(n).\n\n";
    
    return 0;
}

template<class T>
void initializer(List<T> &l)
{
    int size=rand()%6;
    T ch;
    
    cout<<"\tSize of "<<size<<'.'<<(size ? "\n": "");
    
    for(int i=0; i < size; i++)
    {
        cout<<"\t\tType a character: ";
        cin>>ch;
        l.pull(ch);
    }
    
    cout<<"\t\t\t";
}
