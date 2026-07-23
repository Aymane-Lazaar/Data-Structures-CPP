#pragma once

#include "../DS/clsDynamicArray.h"

template <class T>
class clsMyQueueArr
{

protected:
    // Composition
    clsDynamicArray<T> _MyList;

public:
    void push(T Item)
    {
        _MyList.InsertAtEnd(Item);
    }
    void pop()
    {
        _MyList.DeleteFirstItem();
    }

    void Print()
    {
        _MyList.PrintList();
    }

    int Size()
    {
        return _MyList.Size();
    }

    bool IsEmpty()
    {
        return _MyList.IsEmpty();
    }

    T front()
    {
        return _MyList.GetItem(0);
    }

    T back()
    {
        return _MyList.GetItem(Size() - 1);
    }

    T GetItem(int Index)
    {
        return _MyList.GetItem(Index);
    }

    void Reverse()
    {
        _MyList.Reverse();
    }

    void UpdateItem(int Index, T NewValue)
    {
        _MyList.SetItem(Index, NewValue);
    }

    void InsertAfter(int Index, T NewValue)
    {
        _MyList.InsertAfter(Index, NewValue);
    }

    void InsertBefore(int Index, T NewValue)
    {
        _MyList.InsertBefore(Index, NewValue);
    }

    void InsertAtFront(T Value)
    {
        _MyList.InsertAtBeginning(Value);
    }

    void InsertAtBack(T Value)
    {
        _MyList.InsertAtEnd(Value);
    }

    void Clear()
    {
        _MyList.Clear();
    }
};

/*Expline Why we use Composition not Inheritance

سؤال ممتاز. أنت هنا تخلط بين شيئين مختلفين تماماً:

## 1. `#include "clsDblLinkedList.h"`

هذا فقط يجعل المترجم يرى تعريف الكلاس.

```cpp id="i1"
#include "clsDblLinkedList.h"
```

بدونه لا يعرف ما هو:

```cpp id="i2"
clsDblLinkedList<T>
```

فـ `#include` ليس وراثة (Inheritance)، بل مجرد استيراد للتعريف.

---

## 2. ما فعلته أنت (Composition)

كتبت:

```cpp id="i3"
protected:
    clsDblLinkedList<T> _MyList;
```

هذا يعني:

> Queue تحتوي Linked List بداخلها.

العلاقة:

```text id="i4"
Queue HAS-A LinkedList
```

---

مثال:

```cpp id="i5"
_MyList.InsertAtEnd(Item);
```

أنت تستخدم الـ Linked List داخلياً لتنفيذ الـ Queue.

---

## 3. لو استعملت Inheritance

ستكتب:

```cpp id="i6"
class clsMyQueue : public clsDblLinkedList<T>
{
};
```

العلاقة تصبح:

```text id="i7"
Queue IS-A LinkedList
```

أي:

> Queue نوع من Linked List

وهذا غير صحيح منطقياً.

---

## ماذا يحدث مع الوراثة؟

سيصبح بإمكان المستخدم فعل:

```cpp id="i8"
clsMyQueue<int> q;

q.InsertAtBeginning(100);
q.DeleteLastNode();
q.Reverse();
```

❌ وهذا يكسر مفهوم الـ Queue.

لأن الـ Queue يجب أن تسمح فقط بـ:

```cpp id="i9"
push()
pop()
front()
back()
```

---

## لماذا Composition أفضل هنا؟

لأنك تخفي العمليات غير المسموح بها:

```cpp id="i10"
class clsMyQueue
{
protected:
    clsDblLinkedList<T> _MyList;
};
```

المستخدم لا يستطيع كتابة:

```cpp id="i11"
q.InsertAtBeginning(...)
```

لأن `_MyList` مخفي.

---

## قاعدة مهمة في OOP

إذا كانت العلاقة:

```text id="i12"
HAS-A
```

استخدم Composition.

مثال:

* Car has an Engine
* Queue has a LinkedList

---

إذا كانت العلاقة:

```text id="i13"
IS-A
```

استخدم Inheritance.

مثال:

* Dog is an Animal
* Circle is a Shape

---

## في حالتك

```cpp id="i14"
Queue HAS-A LinkedList
```

لذلك ما فعلته:

```cpp id="i15"
clsDblLinkedList<T> _MyList;
```

هو التصميم الصحيح والأفضل من الوراثة. ✅

أما `#include "clsDblLinkedList.h"` فهو فقط لجعل المترجم يعرف تعريف `clsDblLinkedList`، وليس له علاقة بالوراثة أو الـ Composition.

*/

/*Why We Dont Inherite Protected or Private?

نعم ✅ يمكن ذلك.

مثلاً:

```cpp
template <class T>
class clsMyQueue : protected clsDblLinkedList<T>
{
};
```

هنا كل أعضاء `public` و `protected` في `clsDblLinkedList` تصبح `protected` داخل `clsMyQueue`.

---

مثال:

```cpp
clsMyQueue<int> q;

q.InsertAtEnd(10); // ❌ خطأ
```

لن يعمل لأن `InsertAtEnd` أصبحت `protected`.

---

لكن السؤال ليس: **هل يمكن؟**

السؤال هو: **هل يجب؟**

في تصميم الـ Queue، الوراثة ليست مناسبة غالباً لأن:

```text
Queue IS-A LinkedList ? ❌
Queue HAS-A LinkedList ? ✅
```

الـ Queue ليست نوعاً من الـ Linked List، بل تستخدم Linked List داخلياً.

---

حتى لو استعملت:

```cpp
class clsMyQueue : protected clsDblLinkedList<T>
```

فأنت ما زلت ترث كل الدوال:

```cpp
InsertAtBeginning()
DeleteLastNode()
Reverse()
Find()
...
```

ويمكنك استخدامها داخل `clsMyQueue`.

مثلاً:

```cpp
void Test()
{
    InsertAtBeginning(100); // مسموح داخل الكلاس
}
```

وهذا قد يسمح لك عن طريق الخطأ بكسر قواعد الـ Queue أثناء تطوير الكلاس.

---

أما مع الـ Composition الذي استعملته:

```cpp
class clsMyQueue
{
protected:
    clsDblLinkedList<T> _MyList;
};
```

فأنت تجبر نفسك على استعمال فقط ما تحتاجه:

```cpp
_MyList.InsertAtEnd();
_MyList.DeleteFirstNode();
```

ويكون التصميم أوضح.

---

لذلك:

* `public inheritance` ❌ غير مناسب هنا.
* `protected inheritance` ✔️ ممكن تقنياً.
* `composition (HAS-A)` ✔️ هو التصميم الأفضل والأكثر استخداماً لبناء Queue فوق Linked List.


*/