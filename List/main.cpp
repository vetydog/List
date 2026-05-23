#include "List.h"

int main()
{
    List<int> list;

    list.AddToHead(10);
    list.AddToTail(20);
    list.AddToTail(30);

    list.Show();

    list.DeleteFromTail();
    list.Show();
    list.DeleteFromHead();
    list.Show();
    //list.DeleteAll();

    list.AddToTail(20);
    list.AddToTail(30);

    list.InsertAt(2, 500);
    list.Show();
    list.DeleteAt(2);
    list.Show();
    cout << list.Find(20)<<endl;
    list.FindAndReplace(20, 30);
    list.Show();
    list.InsertAt(4, 500);
    list.Reverse();
    list.Show();

    list.DeleteAll();
    list.Show();
}