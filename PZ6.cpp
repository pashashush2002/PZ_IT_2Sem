#include <iostream>

template <typename T>
struct mylist
{
    T data; // поле данных
    int id;
    int accessCount;
    mylist<T>* after; // указатель на следующий элемент
    mylist<T>* before; // указатель на предыдущий элемент
};

template <typename T>
mylist<T>* set_root(T a)  // а- значение первого узла
{
    mylist<T>* l;
    // выделение памяти под корень списка
    l = new mylist<T>;
    l->data = a;
    l->id = 0;
    l->accessCount = 0;
    l->after = NULL; // указатель на следующий узел
    l->before = NULL; // указатель на предыдущий узел
    return(l);
}

template <typename T>
mylist<T>* append_item(mylist<T>* l, T number)
{
    mylist<T>* temp, * indicator;
    static int id = 1;
    temp = new mylist<T>;;
    indicator = l->after; // сохранение указателя на следующий узел
    l->after = temp; // предыдущий узел указывает на создаваемый
    temp->data = number; // сохранение поля данных добавляемого узла
    temp->id = id;
    id++;
    temp->accessCount = 0;
    temp->after = indicator; // созданный узел указывает на следующий узел
    temp->before = l; // созданный узел указывает на предыдущий узел
    if (indicator != NULL)
        indicator->before = temp;
    return(temp);
}


/*
template <typename T>
mylist<T>* delete_item(mylist<T>* l)
{
    mylist<T>* before, * after;
    before = l->before; // узел, предшествующий l
    after = l->after; // узел, следующий за l
    if (before != NULL)
        before->after = l->after; // переставляем указатель
    if (after != NULL)
        after->before = l->before; // переставляем указатель
    free(l); // освобождаем память удаляемого элемента
    return(before);
}

template <typename T>
mylist<T>* delete_root(mylist<T>* root)
{
    mylist<T>* temp;
    temp = root->after;
    temp->before = NULL;
    free(root);   // освобождение памяти текущего корня
    return(temp); // новый корень списка
}
*/


template <typename T>
void show_list(mylist<T>* l)
{
    std::cout << "List: \n";
    mylist<T>* indicator;
    indicator = l;
    do {
        indicator->accessCount++;
        std::cout << indicator->id << " " << indicator->accessCount << " " << indicator->data << "   "; // вывод значения элемента indicator
        indicator = indicator->after; // переход к следующему узлу
    } while (indicator != NULL); // условие окончания обхода
    std::cout << std::endl << std::endl;
}

template <typename T>
void show_item(mylist<T>*& l, int id)
{
    std::cout << "Item: \n";
    mylist<T>* indicator;
    indicator = l;
    do {
        if (indicator->id == id)
        {
            indicator->accessCount++;
            std::cout << indicator->id << " " << indicator->accessCount << " " << indicator->data << std::endl; // вывод значения элемента indicator
            break;
        }
        indicator = indicator->after; // переход к следующему узлу
    } while (indicator != NULL); // условие окончания обхода
    if (indicator->before)
        while ((indicator->accessCount) > (indicator->before->accessCount))
        {
            change(indicator, indicator->before, l);
            indicator->before;
            if (indicator->before == NULL) break;
        }
    while (indicator->before) indicator = indicator->before;
    l = indicator;
    std::cout << std::endl;
}

template <typename T>
mylist<T>* change(mylist<T>* l1, mylist<T>* l2, mylist<T>* head)
{
    // Возвращает новый корень списка
    mylist<T>* bef1, * bef2, * aft1, * aft2;
    bef1 = l1->before;  // узел предшествующий l1
    bef2 = l2->before;  // узел предшествующий l2
    aft1 = l1->after; // узел следующий за l1
    aft2 = l2->after; // узел следующий за l2
    if (l2 == aft1)  // обмениваются соседние узлы
    {
        l2->after = l1;
        l2->before = bef1;
        l1->after = aft2;
        l1->before = l2;
        if (aft2 != NULL)
            aft2->before = l1;
        if (l1 != head)
            bef1->after = l2;
    }
    else if (l1 == aft2)  // обмениваются соседние узлы
    {
        l1->after = l2;
        l1->before = bef2;
        l2->after = aft1;
        l2->before = l1;
        if (aft1 != NULL)
            aft1->before = l2;
        if (l2 != head)
            bef2->after = l1;
    }
    else  // обмениваются отстоящие узлы
    {
        if (l1 != head)  // указатель before можно установить только для элемента,
            bef1->after = l2; // не являющегося корневым
        l2->after = aft1;
        if (l2 != head)
            bef2->after = l1;
        l1->after = aft2;
        l2->before = bef1;
        if (aft2 != NULL) // указатель after можно установить только для элемента,
            aft2->before = l1; // не являющегося последним
        l1->before = bef2;
        if (aft1 != NULL)
            aft1->before = l2;
    }
    if (l1 == head)
        return(l2);
    if (l2 == head)
        return(l1);
    return(head);
}

int main()
{
    mylist<int>* a;
    a = set_root(100);
    show_list(a);
    append_item(a, 800);
    show_list(a);
    show_item(a, 1);
    show_list(a);
    append_item(a, 500);
    show_list(a);
    show_item(a, 0);
    show_list(a);
    show_item(a, 1);
    show_list(a);
    show_item(a, 1);
    show_list(a);
    delete a;
    return 0;
}