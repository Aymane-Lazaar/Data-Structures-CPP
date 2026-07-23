#include <iostream>
#include "../DS/clsDblLinkedList.h"

using namespace std;

int main()
{

    clsDblLinkedList<int> MydblLinkedList;

    MydblLinkedList.InsertAtBeginning(5);
    MydblLinkedList.InsertAtBeginning(4);
    MydblLinkedList.InsertAtBeginning(3);
    MydblLinkedList.InsertAtBeginning(2);
    MydblLinkedList.InsertAtBeginning(1);

    MydblLinkedList.PrintList();

    cout << "\nSize: " << MydblLinkedList.Size() << endl;

    // MydblLinkedList.UpdateItem(5, 500);
    MydblLinkedList.InsertAfter(2, 500);
    MydblLinkedList.PrintList();

    return 0;
}