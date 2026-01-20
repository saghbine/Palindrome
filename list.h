//
//  list.h
//  CTCI 2.6 Palindrome
//
//  Created by daniel saghbine on 1/20/26.
//

#ifndef list_h
#define list_h

#include <iostream>
using namespace std;

template<class T>
class List;

template<class T>
class Node
{
    T data;
    Node<T>* next;
    
    Node(const T &e){data=e; next=NULL;}
    
    friend class List<T>;
    friend List<int> Sum_Lists(const List<int> &l1, const List<int> &l2);
    
public:
    const T &info(){return data;}
};

template<class T>
class List
{
    Node<T>* head;
    
    void remove(Node<T>* p){Node<T>* d=p->next; p->next=d->next; delete d;}
    void swap(T &e1, T &e2){T temp=e1; e1=e2; e2=temp;}
    
    int count() const
    {
        int counter=0;
        
        for(Node<T>* it=head; it != NULL; it=it->next)
            counter++;
        
        return counter;
    }
    
    friend List<int> Sum_Lists(const List<int> &l1, const List<int> &l2);
    
public:
    List(){head=NULL;}
    List(const List<T> &og);
    void push(const T &e){Node<T>* n=new Node<T>(e); n->next=head; head=n;}
    
    void show() const
    {
        for(Node<T>* it=head; it != NULL; it=it->next)
            cout<<it->data<<(it->next != NULL ? "->" : "");
    }
    
    void Remove_Dups()
    {
        if(head == NULL || head->next == NULL) // if singly-linked-list is empty or just includes head
            return;
        
        for(Node<T>* it1=head; it1->next != NULL; it1=it1->next) // for it1 @ head...(second-to-last)node in singly-linked-list
            for(Node<T>* it2=it1; it2 != NULL; it2=it2->next) // for it2 @ it1...tail in singly-linked-list
                while(it2->next != NULL && it1->data == it2->next->data) // while it2 isn't tail and it1 is equal to it2's next
                    remove(it2); // unlink and delete it2's next from singly-linked-list
    }
    
    const T &Return_Kth_to_Last(int k) // k is kth-to-last position in singly-linked-list
    {
        int size=count(); // size is size of singly-linked-list
        
        if(k < 1 || k > size) // if k is invalid
            throw "Function ended with exit code: "+ (head != NULL ? to_string(k) : to_string(0));
        
        Node<T>* kth=head; // kth points to head of singly-linked-list
        
        for(int c=size; c > k; kth=kth->next, c--); // kth points to kth-to-last node of singly-linked-list
        
        return kth->data; // return kth-to-last element in singly-linked-list
    }
    
    void Delete_Middle_Node(Node<T>* dm) // dm is middle node in singly-linked-list to delete
    {
        if(head == NULL || dm == NULL || dm == head || dm->next == NULL) // if singly-linked-list is empty or dm is just invalid
            return;
        
        Node<T>* it=head; // it points to head of singly-linked-list
        
        for(; it->next != NULL && it->next != dm; it=it->next); // it points to tail or node right before dm in singly-linked-list
        
        if(it->next != NULL) // if it points to node right before dm in singly-linked-list
            remove(it); // unlink and delete it's next from singly-linked-list
    }
    
    void reverse()
    {
        if(head == NULL || head->next == NULL)
            return;
        
        Node<T>* it1=NULL;
        Node<T>* it2=head;
        Node<T>* it3=head->next;
        
        for(; it2 != NULL; it1=it2, it2=it3, it3= it2 != NULL ? it3->next : NULL)
            it2->next=it1;
        
        head=it1;
    }
    
    bool Palindrome() const;
    void Partition(const T &part);
    void pull(const T &e);
    Node<T>* npull(const T &e);
    ~List();
    
    class Exception{};
};

template<class T>
List<T>::List(const List<T> &og)
{
    Node<T>* og_it=og.head;
    
    this->head=NULL;
    Node<T>* this_it=this->head;
    
    while(og_it != NULL)
    {
        Node<T>* n=new Node<T>(og_it->data);
        
        for(; this_it != NULL && this_it->next != NULL; this_it=this_it->next);
        
        if(this->head == NULL)
            this_it=this->head=n;
        else
            this_it->next=n;
        
        og_it=og_it->next;
    }
}

template<class T>
bool List<T>::Palindrome() const
{
    if(head == NULL) // this singly-linked-list is empty
        throw Exception(); // throw Exception Handling class
    else if(head->next == NULL) // this singly-linked-list has one node
        return true; // always a palindrome
    
    int count=this->count(); // counts how many nodes in this singly-linked-list
    List<T> copy(*this); // copy constructor from this list to copy list
    Node<T>* it0=this->head; // iterator it0 @ this' head
    Node<T>* it1; // iterator it1
    
    copy.reverse(); // reverse elements in copy list
    it1=copy.head; // it1 @ copy's head.

    for(int i=0; i < count/2; it0=it0->next, it1=it1->next, i++) // for i @ 0...mid
        if(it0->data != it1->data) // compare mirrored elements
            return false; // not a palindrome
    
    return true; // palindrome
}

template<class T>
void List<T>::Partition(const T &part) // part is partition element
{
    if(head == NULL || head->next == NULL) // if singly-linked-list is empty or just includes head
        return;
    
    Node<T>* it2; // ahead node
    
    for(Node<T>* it1=head; it1 != NULL; it1= it2 != NULL ? it1->next : NULL) // for it1 @ head...tail in singly-linked-list
    {
        for(; it1 != NULL && it1->data < part; it1=it1->next); // it1 points to node whose data is greater than or equal to part
        
        for(it2= it1 != NULL ? it1->next : NULL; it2 != NULL && it2->data >= part; it2=it2->next); // it2 points to node whose data is less than part
        
        if(it2 != NULL) // if it2's data is less than part
            swap(it1->data, it2->data); // swap it1's data and it2's data
    }
}

template<class T>
void List<T>::pull(const T &e)
{
    Node<T>* n=new Node<T>(e);
    
    if(head == NULL)
        head=n;
    else
    {
        Node<T>* it=head;
        
        for(; it->next != NULL; it=it->next);
        it->next=n;
    }
}

template<class T>
Node<T>* List<T>::npull(const T &e)
{
    Node<T>* n=new Node<T>(e);
    
    if(head == NULL)
        return head=n;
    else
    {
        Node<T>* it=head;
        
        for(; it->next != NULL; it=it->next);
        return it->next=n;
    }
}

template<class T>
List<T>::~List()
{
    while(head != NULL)
    {
        Node<T>* it=head->next;
        
        delete head;
        head=it;
    }
}

List<int> Sum_Lists(const List<int> &l1, const List<int> &l2) // l1 and l2 are input int singly-linked-lists
{
    if(l1.head == NULL && l2.head == NULL) // if singly-linked-lists are empty
        throw "Function ended with exit code: 0";
    
    List<int> sum; // the sum singly-linked-list of input int singly-linked-lists
    int carryover=0; // carry over for long addition of input int singly-linked-lists
    
    for(Node<int>* it1=l1.head,* it2=l2.head; it1 != NULL || it2 != NULL; it1=it1 != NULL ? it1->next: NULL, it2=it2 != NULL ? it2->next: NULL) // for it1 @ head1...tail1 & it2 @ head2...tail2 in singly-linked-lists
    {
        int d1= it1 != NULL ? it1->data : 0; // current digit d1 of it1
        int d2= it2 != NULL ? it2->data : 0; // current digit d2 of it2
        int result=carryover+d1+d2; // result of adding current digits d1 and d2
        
        if(result >= 10) // result is greater than or equal to 10
        {
            sum.pull(result%10); // store one's place in sum
            carryover=1; // carry over 1 to next addition of digits
        }
        else // result is less than 10
        {
            sum.pull(result); // store result in sum
            carryover=0; // nothing to carry over
        }
    }
    
    if(carryover == 1) // one last carry over
        sum.pull(carryover); // add most significant digit 1 to sum
    
    return sum; // return sum singly-linked-list
}

#endif /* list_h */
